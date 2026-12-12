"""Deploy an installed title over VitaCompanion USB."""
from contextlib import ExitStack, contextmanager
from functools import partial
from itertools import count
from pathlib import Path
import os
import re
import struct
import sys
import time

VID, PID = 0x054C, 0x069B
HEADER = struct.Struct("<4sII")
CHUNK = 16384
HELLO, COMMAND, OPEN, WRITE, CLOSE, READ, MKDIR = 0, 1, 2, 3, 4, 5, 7


# region USB connection
def only(devices):
    if len(devices) != 1:
        raise OSError(f"Expected one Vita USB device, found {len(devices)}.")
    return devices[0]


@contextmanager
def connection():
    port = os.getenv("VITA_USB_PORT")
    if port or sys.platform != "darwin":
        from serial import Serial
        from serial.tools import list_ports
        port = port or only([p.device for p in list_ports.comports() if (p.vid, p.pid) == (VID, PID)])
        with Serial(port, 115200, timeout=5, write_timeout=5, exclusive=True) as serial:
            yield serial.write, serial.read
        return

    import libusb_package
    import usb.util
    device = only(list(libusb_package.find(find_all=True, idVendor=VID, idProduct=PID)))
    with ExitStack() as cleanup:
        cleanup.callback(usb.util.dispose_resources, device)
        for interface in (0, 1):
            usb.util.claim_interface(device, interface)
        # macOS exposes USB endpoints directly. Open the CDC session at 115200 8N1.
        device.ctrl_transfer(0x21, 0x20, 0, 0, struct.pack("<IBBB", 115200, 0, 0, 8))
        device.ctrl_transfer(0x21, 0x22, 3, 0, b"")
        cleanup.callback(device.ctrl_transfer, 0x21, 0x22, 0, 0, b"")
        yield partial(device.write, 0x02, timeout=5000), lambda size: device.read(0x83, max(512, size), 5000)
# endregion


# region VitaCompanion protocol
@contextmanager
def session():
    with connection() as (write, read):
        sequence = count(1)

        def request(op, payload=b""):
            tag = (next(sequence) & 0xffff) << 16 | op
            frame = HEADER.pack(b"VCU1", len(payload), tag) + payload
            if write(frame) != len(frame):
                raise OSError("Incomplete USB write.")
            reply = bytearray()
            needed = HEADER.size
            while len(reply) < needed:
                chunk = read(needed - len(reply))
                if not chunk:
                    raise OSError("Vita USB timed out.")
                reply.extend(chunk)
                if needed == HEADER.size and len(reply) >= needed:
                    magic, size, echo = HEADER.unpack_from(reply)
                    if magic != b"VCU1" or echo != tag or not 4 <= size <= CHUNK + 4:
                        raise OSError("Invalid VitaCompanion reply.")
                    needed += size
            status, = struct.unpack_from("<i", reply, HEADER.size)
            if status & 0xffffffff == 0x80010002:
                raise FileNotFoundError("File not found on Vita.")
            if status:
                raise OSError(f"Vita USB operation {op} failed (0x{status & 0xffffffff:08x}).")
            return reply[HEADER.size + 4:]

        if request(HELLO) != b"vitacompanion-usb/1":
            raise OSError("Unsupported VitaCompanion version.")
        yield request
# endregion


def deploy(title, eboot, assets):
    # region Deployment files
    if not re.fullmatch(r"[A-Z0-9]{9}", title) or not eboot.is_file():
        raise ValueError(f"Invalid title or missing executable: {title}, {eboot}")
    files = {Path("eboot.bin"): eboot}
    for folder in ("shader", "cooked"):
        paths = sorted(p for p in (assets / folder).rglob("*") if p.is_file())
        if not paths:
            raise OSError(f"No assets in {assets / folder}")
        files.update((Path("asset") / p.relative_to(assets), p) for p in paths)
    # endregion

    # region Upload and launch
    with session() as request:
        reply = request(COMMAND, f"quit {title}".encode()).strip()
        if reply not in (b"Quit.", b"Error: cannot quit the app. Is the TITLEID correct?"):
            raise OSError(reply.decode(errors="replace"))

        root = f"ux0:/app/{title}"
        for parent in sorted({p for path in files for p in path.parents} - {Path(".")}):
            request(MKDIR, f"{root}/{parent.as_posix()}\0".encode())
        for path, source in files.items():
            size = source.stat().st_size
            print(f"[Vita USB] Uploading {path} ({size / 1024:.1f} KB)...", flush=True)
        
            with source.open("rb") as stream:
                request(OPEN, f"{root}/{path.as_posix()}\0".encode())
        
                uploaded = 0
                while chunk := stream.read(CHUNK):
                    request(WRITE, chunk)
                    uploaded += len(chunk)
        
                request(CLOSE)
        
            print(f"[Vita USB] Uploaded {path} ({uploaded / 1024:.1f} KB).", flush=True)
        if request(COMMAND, f"launch {title}".encode()).strip() != b"Launched.":
            raise OSError(f"Failed to launch {title}.")
        print(f"[Vita USB] Launched {title}.")
        # endregion


# region Live game logs
def follow_logs():
    offset = 0
    with session() as request:
        while True:
            try:
                reply = request(READ, struct.pack("<Q", offset) + b"ux0:/data/dvl.log\0")
            except FileNotFoundError:
                offset = 0
            else:
                if len(reply) < 8:
                    raise OSError("Invalid VitaCompanion file response.")
                size, = struct.unpack_from("<Q", reply)
                if size < offset:
                    offset = 0
                    continue
                data = reply[8:]
                if data:
                    sys.stdout.buffer.write(data)
                    sys.stdout.buffer.flush()
                    offset += len(data)
                    continue
            time.sleep(0.05)
# endregion


if __name__ == "__main__":
    try:
        if sys.argv[1:] == ["--logs"]:
            follow_logs()
        else:
            deploy(sys.argv[1], Path(sys.argv[2]), Path(sys.argv[3]))
    except KeyboardInterrupt:
        pass
    except (ImportError, OSError, ValueError) as error:
        sys.exit(f"[Vita USB] {error}")
