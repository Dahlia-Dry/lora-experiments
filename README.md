# experiments

Configuration, scripts and results for the physical tests comparing three
network architectures: (A) LoRaWAN, (B) Meshtastic, (C) Hybrid.

## Architectures

| | Sensor | Gateway (`lorawan_gateway_service`) | Responder |
|---|---|---|---|
| A | `lorawan_sensor` | `basicstation` or `udpforwarder`, cloud server | WiFi (`wifi_responder`, or a laptop on MQTT: undecided) |
| B | Meshtastic `SENSOR` | `mesh` (not implemented yet), co-host `ROUTER` | Meshtastic `CLIENT` |
| C | `lorawan_sensor` | `hybrid`, co-host `ROUTER` | Meshtastic `CLIENT` |

The gateway setting lives in `/data/config/gateway.json` on the main host.

## Switching architecture on the gateway

The gateway mode in `/data/config/gateway.json` also selects the co-host
firmware. When the launcher starts (boot, or after `gateway.json` changes) it
flashes the matching image from `/data/cohost/` if the co-host doesn't already
run it, then checks the co-host's Meshtastic region, preset and role.

| Architecture | `lorawan_gateway_service` | Co-host image |
|---|---|---|
| A | `basicstation` or `udpforwarder` | `standard.elf` |
| B | `mesh` | `mesh_b.elf` |
| C | `hybrid` | `mesh_c.elf` |

Copy the images to the gateway once, or whenever they change:

```bash
cd meshtastic
./fw.sh push cohost --host root@GATEWAY_IP                # no filter: mesh_b and mesh_c
./fw.sh push cohost --filter B --host root@GATEWAY_IP     # mesh_b only
./fw.sh push cohost --filter C --host root@GATEWAY_IP     # mesh_c only
./fw.sh push standard --file Co-HostSW.elf --host root@GATEWAY_IP
```

With the link filter B and C need different images, as their tables differ.
Meshtastic settings default to EU_868, LONG_FAST, ROUTER; override with
`MESH_REGION`, `MESH_PRESET` and `MESH_ROLE` in `/data/config/hybrid/mesh.env`.
After flashing by hand, delete `/data/config/cohost-flashed.sha256` so the
launcher reflashes next time. The launcher is in the `gateway-with-yocto` repo
(`launcher.sh`); the `mesh` mode and the flashing are untested on hardware.

## Meshtastic firmware (`meshtastic/`)

Stock [meshtastic/firmware](https://github.com/meshtastic/firmware) at the tag
in `meshtastic/VERSION`. Everything changed or added is in this folder.

| Path | Contents |
|---|---|
| `VERSION` | upstream release tag |
| `boards/` | board definitions, copied over the firmware tree |
| `link-filter/topology.h` | node IDs and allowed links for B and C |
| `link-filter/link_filter.h` | filter logic |
| `patches/link-filter-hook.patch` | calls the filter on each received packet |
| `patches/cohost-spi-clock.patch` | LoRa SPI clock 500 kHz on the co-host (see board notes) |
| `fw.sh` | fetch, build and flash |

Needs `git`, PlatformIO (`pio`) and, for the co-host, SSH access to the gateway.

```bash
cd meshtastic
./fw.sh build node
./fw.sh flash node --port /dev/cu.usbmodemXXXX
./fw.sh flash node --filter B --port /dev/cu.usbmodemXXXX
./fw.sh flash cohost --filter C --host root@GATEWAY_IP
```

The firmware is fetched into `.build/` (not committed) and reset on every run,
so don't edit it there. Without `--filter` the source is stock apart from
`boards/` and the co-host SPI clock patch, which only affects `arch1_cohost`.

For a diagnostic build, pass extra compiler flags with `FW_EXTRA_FLAGS`, e.g.
RadioLib's SPI trace on the co-host console:

```bash
FW_EXTRA_FLAGS="-DRADIOLIB_DEBUG_BASIC -DRADIOLIB_DEBUG_SPI -DRADIOLIB_DEBUG_PORT=Serial1" \
  ./fw.sh push cohost --filter C --host root@GATEWAY_IP
```

### Link filter

1. Flash without `--filter`, then note each node number (`meshtastic --info`).
2. Put the last byte of each into `link-filter/topology.h`.
3. Flash again with `--filter B` or `--filter C`. Reflash when changing
   architecture, since the tables differ.

- A packet is dropped if its last transmitter is not a neighbour in the table.
  Dropped packets still occupy air time.
- Links are on or off; weak links count as on.
- Nodes not in the table hear everything, but listed nodes don't hear them.
- Drops are logged at debug level as `LinkFilter drop`.

### Board notes

- `hybrid_node`: LED and button pins follow the stock XIAO S3 variant and are
  not verified against the carrier (its `pins.h` uses GPIO21 for the LED).
- `arch1_cohost`: two stability fixes, a larger UART receive buffer and a
  larger main task stack. The stack fix patches the installed arduino-pico
  framework package, outside the firmware tree.
- `arch1_cohost` LoRa SPI clock is 500 kHz instead of Meshtastic's 4 MHz
  (`patches/cohost-spi-clock.patch`). At 4 MHz the SX1276 does not answer:
  RadioLib reads its version register as `0x00` and reports
  `RF95 init result -2` / `No RF95 radio`, and every send fails with
  `NO_INTERFACE`. The standard Co-HostSW firmware runs the same radio at
  500 kHz (`PicoHal` default). 500 kHz was confirmed on hardware; rates in
  between were not tried.
- Reflashing can keep old settings; check region, preset and role afterwards.

### Status

- `arch1_cohost`: built and flashed on a gateway (2026-12-08). Boots, answers
  the client API and initialises the radio at 500 kHz. Mesh transmission to
  another node not yet confirmed.
- `hybrid_node`: built and flashed; running stock settings.
- Link filter: not yet tested (node IDs in `topology.h` not filled in).

## Planned layout

Folders are added as they get content. LoRaWAN link filtering is not set up yet.

| Folder | Contents |
|---|---|
| `meshtastic-configs/` | sensor, responder and co-host settings |
| `gateway-configs/` | one per architecture |
| `topology/` | which node may hear which (link table) |
| `scripts/` | log collection, analysis |
| `results/` | one folder per test run |

## Related repos (siblings of this one)

| Path | Contents |
|---|---|
| `hybrid_node/firmware/` | LoRaWAN sensor and WiFi responder firmware |
| `gateway-with-yocto/` | gateway image: modes and hybrid bridge |
| `LoRa_Compare/` | simulator |

Keep passwords and LoRaWAN or Meshtastic keys out of this repo.
