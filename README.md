# Trapseal

Trapseal is a small offline C command-line tool for conservative home sewer-odor triage centered on plumbing trap seals. It turns fixture facts, odor observations, and safety stop conditions into:

- a deterministic mechanism card,
- a safe action card,
- a refill/reminder cadence for rarely used drains, and
- a plumber/landlord-ready observation report.

It is intentionally **not** a gas detector, emergency service, plumbing inspection, product recommender, drain-chemical recipe app, or plumbing-code compliance tool.

## Safety disclaimer

Evacuate or call the appropriate professionals for strong sewer gas, sewage backup/blackwater, illness symptoms, suspected natural-gas leak, chemical mixing, multi-unit spread, vulnerable residents in an unsafe area, or any condition that feels unsafe. Trapseal never verifies gas levels or code compliance and does not tell you to disassemble plumbing.

## Build

```sh
make
```

## Test

```sh
make test
```

The tests use the bundled `greatest.h` C test framework and cover dry-trap identification, siphonage/vent escalation, red flags, biofilm boundaries, leak/backflow concerns, reminder cadence, report rendering, and safety disclaimers.

## Usage

```sh
./trapseal --help
./trapseal sample > case.txt
./trapseal assess case.txt
./trapseal report case.txt
```

## Input format

`assess` and `report` read a simple local `key=value` file. Blank lines and `# comments` are ignored.

Important fields include:

```text
room=Basement laundry
fixture_type=floor drain
drain_type=floor drain trap
smell_profile=sewer / rotten egg near drain
season_context=winter heating season dry air
weather_context=dry week, dehumidifier running
use_frequency_days=45
days_since_last_use=50
intensity=5
localized=yes
floor_drain=yes
gurgle=no
bubble=no
slow_drain=no
backup=no
visible_leak=no
biofilm=no
repeated_after_refill=no
recurrence_days=-1
multi_fixture=no
natural_gas_suspected=no
illness_symptoms=no
chemical_mixing=no
fan_hvac_pressure=no
recent_plumbing_work=no
renter=no
multi_unit=no
vulnerable_residents=no
septic=no
recent_changes=no recent plumbing work
actions_tried=none yet
```

Run `./trapseal sample` to print a complete starter file.

## Triage routes

Trapseal uses deterministic scores and red-flag gates:

1. **Safety stop: route away from DIY** — suspected gas, sewage backup, symptoms, unsafe chemical mixing, strong whole-house odor, multi-unit spread, or vulnerable-resident high intensity.
2. **Dry trap / evaporated seal likely** — rare use, floor drain, dry season/heating season, localized sewer-like smell, no vent/backflow red flags.
3. **Possible siphonage or venting issue** — gurgling, bubbling, slow drains, repeated odor shortly after refill, multi-fixture pattern, recent plumbing/HVAC changes.
4. **Biofilm or organic drain odor likely** — musty/slimy/organic local drain-surface odor without a sewer-gas pattern.
5. **Leak, backflow, or branch-drain concern** — visible leak or backflow-like observations requiring landlord/plumber attention.
6. **Unknown / observe and document** — insufficient pattern; record timing, fans/HVAC state, fixture use, weather, and safe refill observations.

## Files

- `main.c` — thin CLI and argument handling.
- `trapseal.c` / `trapseal.h` — data model, parser, scoring, action-card renderer, report renderer.
- `test_trapseal.c` — C unit tests.
- `greatest.h` — test framework.
- `Makefile` — build and test targets.
