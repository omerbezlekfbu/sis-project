# Student Information System (SIS)

A C++ command-line Student Information System that runs inside Docker containers and stores data in a PostgreSQL database.

> System Programming Term Project – Fenerbahçe University

## Features (planned)

- Add, list, update and delete student records (ID, name, surname, department, email)
- PostgreSQL connection with libpqxx
- Transaction management (commit / rollback)
- Input validation and meaningful error messages
- Logging of operations and errors
- Unit and integration tests

## Architecture

- **PostgreSQL container**: official `postgres` image, data stored in a named volume
- **Application container**: built from this repository's Dockerfile
- **Private bridge network** between the two containers
- **Bash orchestration scripts** in `scripts/` (Docker Compose is not used)

## Tech Stack

C++17 · CMake · libpqxx · PostgreSQL · Docker · Bash · GitHub Actions

## Project Structure

```
sis-project/
├── include/     # Header files
├── src/         # C++ source files
├── tests/       # Unit and integration tests
├── scripts/     # Bash orchestration scripts
├── LICENSE
└── README.md
```

## Status

🚧 Week 1 – Setup & Planning

## Links

- Docker Hub: https://hub.docker.com/r/omerbezlekfbu/sis-project-app (coming soon)

## Author

Ömer Bezlek – [@omerbezlekfbu](https://github.com/omerbezlekfbu)
