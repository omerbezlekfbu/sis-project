# Student Information System (SIS)

[![CI](https://github.com/omerbezlekfbu/sis-project/actions/workflows/ci.yml/badge.svg)](https://github.com/omerbezlekfbu/sis-project/actions/workflows/ci.yml)

A C++ command-line Student Information System that runs in Docker containers and stores its data in PostgreSQL. The containers are managed with plain Bash scripts (no Docker Compose).

> System Programming Term Project – Fenerbahçe University – Ömer Bezlek

- **Docker Hub image:** https://hub.docker.com/r/omerbezlekfbu/sis-project-app (`v1.0`, `latest`)
- **Installation:** [INSTALL.md](INSTALL.md)
- **User manual:** [MANUAL.md](MANUAL.md)
- **Wiki (weekly progress notes):** https://github.com/omerbezlekfbu/sis-project/wiki

## Features

- Add, list, show, update and delete students (ID, name, surname, department, e-mail)
- PostgreSQL access with libpqxx, parameterized queries (no SQL injection)
- Every write runs in a transaction: on any error it is rolled back
- Input validation with clear error messages and exit codes
- Logging of operations and errors to `logs/sis.log`
- 17 unit and integration tests (GoogleTest), run by GitHub Actions on every push

## Architecture

```
            host (WSL2 Ubuntu)
  ./sis add ...      ./scripts/*.sh
        │                   │  docker commands
        ▼                   ▼
 ┌───────────────── sis-network (private bridge) ─────────────────┐
 │                                                                │
 │  ┌──────────────────────┐    SQL :5432   ┌──────────────────┐  │
 │  │ sis-app (short-lived)│ ─────────────▶ │ sis-db           │  │
 │  │ omerbezlekfbu/       │                │ postgres:latest  │  │
 │  │ sis-project-app      │                └────────┬─────────┘  │
 │  └──────────────────────┘                         │            │
 └───────────────────────────────────────────────────┼────────────┘
                                                     ▼
                                     named volume: sis-db-data
```

- **Database container:** official `postgres` image, data in the named volume `sis-db-data`
- **Application container:** built from this repository's multi-stage `Dockerfile`; each `./sis` command starts it, runs one command and removes it
- The application finds the database by its container name `sis-db` on the private network

## Quick start

```bash
git clone git@github.com:omerbezlekfbu/sis-project.git
cd sis-project
cp .env.example .env          # then change POSTGRES_PASSWORD
./scripts/start.sh            # network, volume, PostgreSQL, image, connection check

./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001

./scripts/stop.sh             # stop (data is kept)
```

See [INSTALL.md](INSTALL.md) for requirements and [MANUAL.md](MANUAL.md) for all commands.

## Scripts

| Script | What it does |
|---|---|
| `scripts/start.sh` | Creates network and volume, starts PostgreSQL, waits with `pg_isready`, builds the image, checks the connection. Safe to run again. |
| `scripts/stop.sh` | Removes the containers and the network. Keeps the data volume. |
| `scripts/status.sh` | Shows containers, network, volume, image and database readiness. |
| `scripts/reset.sh` | Runs `stop.sh` and deletes the data volume (asks first; `--yes`, `--all`). |
| `scripts/push.sh` | Pushes the image to Docker Hub (`./scripts/push.sh v1.0`). |
| `./sis` | Runs one application command in a container. |

All scripts use `set -euo pipefail`, a `trap` on exit, read settings from `.env` and pass `shellcheck`.

## Project structure

```
sis-project/
├── .github/workflows/ci.yml   # GitHub Actions: shellcheck, build, tests, Docker image
├── include/                   # Header files
├── src/                       # C++ sources (CLI, validation, repository, logger, config)
├── tests/                     # GoogleTest unit and integration tests
├── scripts/                   # start.sh, stop.sh, status.sh, reset.sh, push.sh
├── sis                        # Wrapper to run the CLI in a container
├── CMakeLists.txt
├── Dockerfile
├── .env.example
├── INSTALL.md
├── MANUAL.md
└── LICENSE
```

## Development and tests

```bash
cmake -S . -B build -DSIS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure   # integration tests need a database (see MANUAL.md)
```

## Tech stack

C++17 · CMake · libpqxx · PostgreSQL · Docker · Bash · GoogleTest · GitHub Actions

## License

MIT – see [LICENSE](LICENSE).
