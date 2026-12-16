# Installation Guide

## Requirements

- Ubuntu 22.04 or newer (WSL2 with Ubuntu also works)
- Docker Engine
- Git

For local builds and tests only: `g++`, `cmake`, `make`, `libpqxx-dev`, `libpq-dev`, `libgtest-dev`, `shellcheck`.

## 1. Install Docker

~~~bash
sudo apt update
sudo apt install -y docker.io git
sudo systemctl enable --now docker
sudo usermod -aG docker "$USER"
~~~

Log out and back in, then check:

~~~bash
docker run --rm hello-world
~~~

On WSL without systemd, start the service with `sudo service docker start`.

## 2. Get the project

~~~bash
git clone https://github.com/Angelica3-3/sis-project.git
cd sis-project
~~~

## 3. Configure (optional)

The first run of `start.sh` copies `.env.example` to `.env`. To change the database password or names, edit `.env` before starting. `.env` is ignored by Git.

## 4. Start the system

~~~bash
./scripts/start.sh
~~~

The first run downloads the PostgreSQL image and builds the application image, which takes a few minutes. Running the script again is safe.

## 5. Check that it works

~~~bash
./scripts/status.sh
./sis list
~~~

## Using the published image instead of building

~~~bash
docker pull mwinkeu3/sis-project-app:latest
~~~

## Build and test locally (optional)

~~~bash
sudo apt install -y g++ cmake make libpqxx-dev libpq-dev libgtest-dev shellcheck
cmake -S . -B build -DSIS_BUILD_TESTS=ON
cmake --build build
ctest --test-dir build --output-on-failure
shellcheck scripts/*.sh sis tests/integration.sh
~~~

## Uninstall

~~~bash
./scripts/reset.sh --yes     # removes containers, network and data
docker rmi mwinkeu3/sis-project-app:latest
~~~

## Troubleshooting

| Problem | Solution |
|---|---|
| `permission denied` for Docker | Log out and back in after `usermod`, or run `newgrp docker` |
| Cannot connect to the Docker daemon | `sudo systemctl start docker` (or `sudo service docker start` on WSL) |
| `start.sh` says PostgreSQL did not become ready | Run `docker logs sis-db`, then `./scripts/reset.sh --yes` and start again |
| Port or name conflicts | `./scripts/stop.sh`, then start again |
