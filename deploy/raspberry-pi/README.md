# Raspberry Pi POSKO deployment (lentera-posko)

The deployed dashboard on the Pi lives in
`/home/lentera-posko/Documents/lentera_system/lentera-dashboard` (Express `server.js`
on port 4000 + `lora_receiver.py`). It has drifted from `web-app/` in this repo;
a copy of the Pi source still needs to be pulled in.

## Data path

Phone → Wi-Fi `LENTERA-SOS` (ESP32 field node) → LoRa 433 MHz (SF7, BW125k, CR4/5,
sync 0x34) → SX1278/Ra-02 on the Pi (SPI0 CE0, DIO0 BCM24) → `lora_receiver.py` →
`POST http://127.0.0.1:4000/api/reports` → ACK back over LoRa to the node.

## Services

| Unit | Runs |
|---|---|
| `lentera-dashboard` | `node server.js` (ports 4000, 8080) |
| `lentera-receiver` | `python3 -u lora_receiver.py` (this folder's unit file) |
| `lentera-map` | tileserver-gl offline map |
| `lentera-osrm` | OSRM routing (port 5000) |

Install the receiver unit:

```bash
cp lentera-receiver.service /etc/systemd/system/
systemctl daemon-reload
systemctl enable --now lentera-receiver
journalctl -u lentera-receiver -f      # watch incoming SOS
```

## `patch_lora_receiver.py`

Applied to the Pi's `lora_receiver.py` on 2026-11-27. It aborts unless every target
string matches exactly once:

- Payload CRC on for the Pi's own ACK transmissions.
- Unreadable packets are logged with length and RSSI.
- Radio health check every 30 s: if the SX1278 leaves RX continuous or loses its
  sync word or modem config, the process exits and systemd restarts it with a full
  radio reset.

## Troubleshooting notes (2026-11-27)

1. **SOS never reached the dashboard.** `lora_receiver.py` was not running at all;
   nothing started it. Fixed with `lentera-receiver.service`.
2. **SOS failed again with the node next to the Pi.** At about −37 dBm the SX1278
   was overloaded: it detected the signal but decoded zero headers
   (RegRxHeaderCnt = 0). **Keep the ESP32 node at least 3 m from the Pi.**
3. **Pi rebooted under load.** `vcgencmd get_throttled` returned `0x50005`
   (under-voltage now and earlier, CPU throttled). Use the official 5.1 V / 3 A
   USB-C supply and a short, thick cable. Check with `vcgencmd get_throttled`;
   `0x0` is healthy.

## Snapshots on the Pi (`/root/`)

| Snapshot | State |
|---|---|
| `snapshot-20261104-062847` | Original `/etc` plus app code |
| `snapshot-20261104-064352-before-receiver-service` | Before the receiver service |
| `snapshot-20261104-064435-after-receiver-service` | After the receiver service |
| `snapshot-20261104-070615-before-stability` | Includes the unpatched `lora_receiver.py` |
| `snapshot-20261104-070720-after-stability` | Current state |

The Pi's clock is wrong, so the dates read Nov 4. Restore `/etc` with
`tar xzpf <snapshot>/etc.tar.gz -C /`.
