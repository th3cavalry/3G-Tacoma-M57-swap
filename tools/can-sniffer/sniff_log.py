#!/usr/bin/env python3
"""Record the CAN sniffer's USB serial output to a candump-style log file.

Usage:
    python3 sniff_log.py                    # auto-detect the board, 500k on can0, 100k on can1
    python3 sniff_log.py --port COM5        # Windows
    python3 sniff_log.py --port /dev/ttyACM0 --b1 500 --b2 100
    python3 sniff_log.py --scan1            # find the bit rate on channel 0 first
    python3 sniff_log.py --replay old.log   # test the script without hardware

While recording, type a note and press Enter ("selector to D", "brake pressed").
Notes go into <log>.notes.txt with the device timestamp of the last frame seen,
so they line up with the log in SavvyCAN or any spreadsheet.

Needs pyserial:  pip install pyserial
By default frames with ID 0x380 (the vehicle identification number) are blanked
before they are written, so the log can be shared without the VIN.
Use --keep-vin to turn that off.
"""
import argparse
import datetime
import re
import sys
import threading
import time

FRAME_RE = re.compile(r"^\((\d+\.\d+)\) (can[01]) ([0-9A-Fa-f]+)#([0-9A-Fa-f]*R?)\s*$")


def redact(line, redact_vin=True):
    """Return the line to store (VIN frame blanked unless redact_vin is False)."""
    if not redact_vin:
        return line
    m = FRAME_RE.match(line)
    if m and int(m.group(3), 16) == 0x380 and len(m.group(3)) == 3:
        data = m.group(4)
        return "(%s) %s %s#%s" % (m.group(1), m.group(2), m.group(3), "00" * (len(data) // 2))
    return line


class Recorder:
    def __init__(self, out_path, redact_vin=True):
        self.out = open(out_path, "w", buffering=1)
        self.notes = open(out_path + ".notes.txt", "w", buffering=1)
        self.redact_vin = redact_vin
        self.frames = {"can0": 0, "can1": 0}
        self.last_ts = "0.000000"
        self.lock = threading.Lock()
        self.notes.write("# started %s\n" % datetime.datetime.now().isoformat(timespec="seconds"))

    def handle_line(self, raw):
        line = raw.strip()
        if not line:
            return None
        m = FRAME_RE.match(line)
        if m:
            with self.lock:
                self.last_ts = m.group(1)
                self.frames[m.group(2)] += 1
                self.out.write(redact(line, self.redact_vin) + "\n")
            return None
        if line.startswith("#"):
            with self.lock:
                self.notes.write("[device] %s\n" % line)
            return line
        return None  # ignore boot noise

    def note(self, text):
        with self.lock:
            self.notes.write("(%s) NOTE %s\n" % (self.last_ts, text))

    def close(self):
        self.out.close()
        self.notes.close()


def find_port():
    from serial.tools import list_ports
    for p in list_ports.comports():
        if p.vid == 0x303A:  # Espressif native USB
            return p.device
    for p in list_ports.comports():
        if "ACM" in p.device or "usbmodem" in p.device or "USB" in p.device.upper():
            return p.device
    return None


def stdin_notes(rec, stop):
    for text in sys.stdin:
        if stop.is_set():
            return
        text = text.strip()
        if text:
            rec.note(text)
            print("  noted at %s" % rec.last_ts)


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument("--port")
    ap.add_argument("--out", default=None)
    ap.add_argument("--b1", type=int, default=500, help="can0 kbit/s (default 500)")
    ap.add_argument("--b2", type=int, default=100, help="can1 kbit/s (default 100)")
    ap.add_argument("--scan1", action="store_true")
    ap.add_argument("--scan2", action="store_true")
    ap.add_argument("--keep-vin", action="store_true")
    ap.add_argument("--replay", help="read frames from a text file instead of a serial port")
    args = ap.parse_args()

    out = args.out or "can_log_%s.log" % datetime.datetime.now().strftime("%Y%m%d_%H%M%S")
    rec = Recorder(out, redact_vin=not args.keep_vin)

    if args.replay:
        with open(args.replay) as f:
            for line in f:
                rec.handle_line(line)
        rec.close()
        print("wrote %s: can0=%d can1=%d frames" % (out, rec.frames["can0"], rec.frames["can1"]))
        return

    try:
        import serial
    except ImportError:
        print("pyserial is missing. Install it with:  pip install pyserial")
        sys.exit(1)

    port = args.port or find_port()
    if not port:
        print("No serial port found. Plug the board in, or pass --port.")
        sys.exit(1)
    ser = serial.Serial(port, 115200, timeout=0.5)
    time.sleep(0.5)
    for cmd in ("b1 %d" % args.b1, "b2 %d" % args.b2):
        ser.write((cmd + "\n").encode())
    if args.scan1:
        ser.write(b"scan1\n")
    if args.scan2:
        ser.write(b"scan2\n")

    stop = threading.Event()
    threading.Thread(target=stdin_notes, args=(rec, stop), daemon=True).start()
    print("Recording to %s (Ctrl+C to stop). Type a note and press Enter at any time." % out)
    last_print = 0.0
    try:
        while True:
            raw = ser.readline().decode("ascii", errors="replace")
            info = rec.handle_line(raw)
            if info and "MARK" in info:
                print("  " + info)
            if info and "scan" in info:
                print("  " + info)
            now = time.time()
            if now - last_print > 2:
                last_print = now
                print("can0 %d frames | can1 %d frames | last device time %s" %
                      (rec.frames["can0"], rec.frames["can1"], rec.last_ts))
    except KeyboardInterrupt:
        pass
    finally:
        stop.set()
        rec.close()
        print("Saved %s and %s.notes.txt" % (out, out))


if __name__ == "__main__":
    main()
