# Student Information System (SIS)

![CI](https://github.com/Angelica3-3/sis-project/actions/workflows/ci.yml/badge.svg)

A C++ command-line Student Information System that runs in Docker containers and stores data in PostgreSQL. It was built for the System Programming term project.

- **Author:** Angelica Mwinkeu Bankumuna (220304129)
- **Docker Hub image:** https://hub.docker.com/r/mwinkeu3/sis-project-app
- **Repository:** https://github.com/Angelica3-3/sis-project

## Features

- Add, list, update and delete students (ID, name, surname, department, email)
- PostgreSQL access through libpqxx with transactions (commit and rollback)
- Input validation with clear error messages
- File logging of operations and errors
- Unit tests (GoogleTest) and integration tests (Bash)
- Orchestration with Bash scripts only (no Docker Compose)
- GitHub Actions CI pipeline

## Architecture

~~~text
            private bridge network: sis-net
   +----------------------+      +------------------------+
   |  sis-app container   | ---> |   sis-db container     |
   |  C++ CLI (libpqxx)   |      |   postgres:16 (official)|
   +----------------------+      +-----------+------------+
                                             |
                                    named volume: sis-data
~~~

| Component | Description |
|---|---|
| `sis-db` | Official `postgres:16` image, data stored in the named volume `sis-data` |
| `sis-app` | Custom image built from the `Dockerfile`, joined to `sis-net` |
| `sis-net` | Private bridge network, containers reach each other by name |
| `sis-data` | Named volume, data survives `stop.sh` and container removal |

## Quick start

~~~bash
git clone https://github.com/Angelica3-3/sis-project.git
cd sis-project
./scripts/start.sh
./sis add --id 1001 --name Ali --surname Yilmaz --dept CSE --email ali@school.edu
./sis list
./sis update --id 1001 --email ali.yilmaz@school.edu
./sis delete --id 1001
./scripts/stop.sh
~~~

See [INSTALL.md](INSTALL.md) for prerequisites and [MANUAL.md](MANUAL.md) for every command.

## Scripts

| Script | Purpose |
|---|---|
| `scripts/start.sh` | Creates network and volume, starts PostgreSQL, waits with `pg_isready`, builds the app image, runs the app container (safe to run repeatedly) |
| `scripts/stop.sh` | Removes containers and network, keeps the data volume |
| `scripts/reset.sh` | Removes containers, network and the data volume (asks first, `--yes` skips) |
| `scripts/status.sh` | Shows container, network and volume status |
| `scripts/push.sh` | Builds and pushes the image to Docker Hub (`./scripts/push.sh v1.0`) |

All scripts use `set -euo pipefail`, a `trap` for cleanup, and read settings from `.env` (copied from `.env.example` on first start). They pass `shellcheck`.

## Tests

~~~bash
# Unit tests (16 GoogleTest cases)
cmake -S . -B build -DSIS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure

# Integration tests (12 checks against the running stack)
./scripts/start.sh
./tests/integration.sh
~~~

## Project structure

~~~text
.
├── .github/workflows/ci.yml   CI pipeline
├── include/                   headers (validator, repository, logger)
├── src/                       C++ sources
├── tests/                     unit tests and integration script
├── scripts/                   Bash orchestration scripts
├── Dockerfile                 application image
├── CMakeLists.txt             build configuration
├── sis                        wrapper that runs the CLI in the container
└── .env.example               environment variable template
~~~

## Git workflow

Branches: `main`, `develop` and `feature/*`. Direct pushes to `main` and `develop` are blocked by a ruleset. All changes go through Pull Requests with a self-review checklist, and issues are tracked on a GitHub Project board.

## References

- libpqxx documentation: https://pqxx.org/libpqxx/
- PostgreSQL documentation: https://www.postgresql.org/docs/16/
- Docker documentation: https://docs.docker.com/
- Course material: *Linux Command Line and Shell Scripting Bible*, 3rd ed. (Blum, Bresnahan)

## License

MIT, see [LICENSE](LICENSE).
