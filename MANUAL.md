# User Manual

## Overview

The Student Information System stores students in PostgreSQL. You use it through the `./sis` command in the project folder. Each command starts a short-lived application container, runs, prints the result and removes the container.

Start the system first:

```bash
./scripts/start.sh
```

## Commands

| Command | Description |
|---|---|
| `./sis add --id <id> --name <name> --surname <surname> --dept <department> --email <email>` | Add a student |
| `./sis list` | List all students, sorted by ID |
| `./sis get --id <id>` | Show one student |
| `./sis update --id <id> [--name ...] [--surname ...] [--dept ...] [--email ...]` | Change one or more fields |
| `./sis delete --id <id>` | Delete a student |
| `./sis check-db` | Test the database connection and create the table if needed |
| `./sis version` | Show the program version |
| `./sis help` | Show help |

Values with spaces must be in quotes: `--dept "Computer Engineering"`.

### Examples

```bash
$ ./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
Student 1001 added.

$ ./sis add --id 1002 --name "Ömer Faruk" --surname Çelik --dept "Computer Eng" --email omer@school.edu
Student 1002 added.

$ ./sis list
ID        NAME            SURNAME         DEPARTMENT      EMAIL
1001      Ali             Yilmaz          CSE             ali@school.edu
1002      Ömer Faruk      Çelik           Computer Eng    omer@school.edu
2 student(s)

$ ./sis update --id 1001 --email ali.yilmaz@school.edu
Student 1001 updated.

$ ./sis delete --id 1002
Student 1002 deleted.
```

## Input rules

| Field | Rule |
|---|---|
| ID | Positive whole number, 1–9 digits, unique |
| Name, surname | 1–50 characters: letters (Turkish letters allowed), spaces, `-`, `'` |
| Department | 2–50 characters: letters, digits, spaces, `-`, `&` |
| E-mail | Format `user@domain.tld`, at most 100 characters, unique |

## Errors and exit codes

| Exit code | Meaning | Example message |
|---|---|---|
| 0 | Success | `Student 1001 added.` |
| 1 | Invalid input | `Invalid input: E-mail address is not valid (got 'bad-email')` |
| 1 | Student not found | `Not found: no student with ID 1002` |
| 1 | ID or e-mail already used | `Duplicate: a student with ID 1001 already exists (transaction rolled back)` |
| 1 | Database problem | `ERROR: could not connect to the database: ...` |
| 2 | Wrong command usage | `ERROR: missing required option --surname` |

## Transactions

Every change (`add`, `update`, `delete`) runs inside one database transaction. The checks (for example "is this e-mail already used?") and the change happen in the same transaction. If any step fails, the transaction is not committed and PostgreSQL rolls it back, so the database never contains half-finished changes.

## Logs

Every operation and error is appended to `logs/sis.log` in the project folder (times are in UTC):

```
2026-12-18 12:02:11 UTC [INFO] Student 1001 added
2026-12-18 12:02:40 UTC [WARN] add: a student with ID 1001 already exists (rolled back)
2026-12-18 12:03:05 UTC [ERROR] list: connection failed: ...
```

## Scripts

| Script | Description |
|---|---|
| `./scripts/start.sh` | Start everything. Safe to run more than once. |
| `./scripts/status.sh` | Show the state of containers, network, volume, image and database |
| `./scripts/stop.sh` | Stop and remove containers and network. **Data is kept.** |
| `./scripts/reset.sh` | Delete everything including **all data** (asks for confirmation). Options: `--yes` (no question), `--all` (also remove the image) |
| `./scripts/push.sh [vX.Y]` | Push the image to Docker Hub (`docker login` first) |

## Configuration (`.env`)

| Variable | Default | Description |
|---|---|---|
| `POSTGRES_IMAGE` | `postgres:latest` | Database image |
| `POSTGRES_DB` | `sis_db` | Database name |
| `POSTGRES_USER` | `sis_user` | Database user |
| `POSTGRES_PASSWORD` | `change_me` | Database password – change it |
| `NETWORK_NAME` | `sis-network` | Docker network |
| `VOLUME_NAME` | `sis-db-data` | Docker volume for the data |
| `DB_CONTAINER` | `sis-db` | Database container name |
| `APP_CONTAINER` | `sis-app` | Application container name |
| `APP_IMAGE` | `omerbezlekfbu/sis-project-app` | Application image |
| `APP_TAG` | `latest` | Image tag |
| `DB_READY_TIMEOUT` | `30` | Seconds to wait for PostgreSQL |

## Running the tests

Unit tests need no database. Integration tests use a separate table (`students_test`) and are skipped when no database is reachable.

```bash
cmake -S . -B build -DSIS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
```

To run the integration tests against the running database container, expose it temporarily:

```bash
DB_IP=$(docker inspect -f '{{range .NetworkSettings.Networks}}{{.IPAddress}}{{end}}' sis-db)
DB_HOST=$DB_IP DB_PASSWORD=<your password> ctest --test-dir build --output-on-failure
```

GitHub Actions runs all tests against a fresh PostgreSQL service on every push and pull request.
