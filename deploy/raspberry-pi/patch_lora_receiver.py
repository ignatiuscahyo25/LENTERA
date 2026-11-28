import sys

P = "/home/lentera-posko/Documents/lentera_system/lentera-dashboard/lora_receiver.py"
src = open(P, encoding="utf-8").read()

edits = [
    # 1. Payload CRC on for the Pi's own transmissions (ACKs). Reception already
    #    honours the CRC flag sent in each packet header, so old firmware still works.
    ("write_reg(MODEM_CONFIG2, (SPREADING_FACTOR << 4))",
     "write_reg(MODEM_CONFIG2, (SPREADING_FACTOR << 4) | 0x04)"),
    # 2. Log signal strength of unreadable packets so RF problems are visible.
    ('print("[RX] Paket bukan JSON UTF-8 valid", flush=',
     'print(f"[RX] Paket bukan JSON UTF-8 valid (len={len(buf)} RSSI={rssi}; '
     'kemungkinan node terlalu dekat <3m / interferensi)", flush='),
    # 3. Radio health check: if the SX1278 ever leaves RX or loses its config,
    #    exit so systemd (Restart=always) restarts us with a full hardware reset.
    ("        while running:\n            packet = read_packet()",
     "        next_health = time.monotonic() + HEALTH_INTERVAL_S\n"
     "        while running:\n"
     "            if time.monotonic() >= next_health:\n"
     "                next_health = time.monotonic() + HEALTH_INTERVAL_S\n"
     "                check_radio_health()\n"
     "            packet = read_packet()"),
    ("def shutdown_handler(signum, frame):",
     "HEALTH_INTERVAL_S = 30.0\n\n\n"
     "def check_radio_health():\n"
     "    op = read_reg(OP_MODE)\n"
     "    sync = read_reg(SYNC_WORD_REG)\n"
     "    mc1 = read_reg(MODEM_CONFIG1)\n"
     "    if op != (LONG_RANGE | RX_CONTINUOUS) or sync != SYNC_WORD or "
     "mc1 != (BANDWIDTH_BITS | CODING_RATE_BITS):\n"
     "        raise RuntimeError(f\"Radio drift (op=0x{op:02X} sync=0x{sync:02X} "
     "mc1=0x{mc1:02X}); restart untuk reset SX1278\")\n\n\n"
     "def shutdown_handler(signum, frame):"),
]

for old, new in edits:
    n = src.count(old)
    if n != 1:
        sys.exit(f"PATCH ABORTED: expected 1 match, found {n}: {old[:60]!r}")
    src = src.replace(old, new)

compile(src, P, "exec")
open(P, "w", encoding="utf-8").write(src)
print("PATCH OK")
