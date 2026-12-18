# Installation Guide

This guide sets up the Student Information System from scratch on Windows 11 with WSL2, or on any Ubuntu machine.

## 1. Requirements

| Tool | Tested version | Needed for |
|---|---|---|
| Ubuntu (WSL2 or native) | 26.04 LTS | everything |
| Docker Engine | 29.x | running the system |
| Git | 2.53 | getting the code |
| g++, CMake, libpqxx-dev, libgtest-dev | 15.2, 4.2, 7.10, 1.17 | only for building and testing outside Docker |
| shellcheck | 0.11 | only for checking the scripts |

To *run* the system you only need **Docker** and **Git**. The C++ program is compiled inside Docker.

## 2. Ubuntu on Windows (WSL2)

Skip this step on a native Ubuntu machine.

1. Open **PowerShell as administrator** and run:
   ```powershell
   wsl --install -d Ubuntu
   ```
2. Create a Linux user name and password when asked.
3. Update the system:
   ```bash
   sudo apt update && sudo apt upgrade -y
   ```

## 3. Docker Engine

```bash
sudo apt install -y ca-certificates curl
sudo install -m 0755 -d /etc/apt/keyrings
sudo curl -fsSL https://download.docker.com/linux/ubuntu/gpg -o /etc/apt/keyrings/docker.asc
sudo chmod a+r /etc/apt/keyrings/docker.asc

sudo tee /etc/apt/sources.list.d/docker.sources <<EOT
Types: deb
URIs: https://download.docker.com/linux/ubuntu
Suites: $(. /etc/os-release && echo "${UBUNTU_CODENAME:-$VERSION_CODENAME}")
Components: stable
Architectures: $(dpkg --print-architecture)
Signed-By: /etc/apt/keyrings/docker.asc
EOT

sudo apt update
sudo apt install -y docker-ce docker-ce-cli containerd.io docker-buildx-plugin
sudo usermod -aG docker "$USER"
```

Close the terminal and open it again (on WSL: `wsl --shutdown` in PowerShell), then check:

```bash
docker run hello-world
```

## 4. Development tools (optional)

Only needed to build and test without Docker:

```bash
sudo apt install -y build-essential cmake git pkg-config libpqxx-dev libpq-dev libgtest-dev shellcheck
```

## 5. Get the project

```bash
mkdir -p ~/projects && cd ~/projects
git clone https://github.com/omerbezlekfbu/sis-project.git
cd sis-project
```

## 6. Configuration

```bash
cp .env.example .env
nano .env        # change POSTGRES_PASSWORD
```

`.env` is ignored by git, so the password is never committed. All variables have defaults; see `.env.example`.

## 7. Start the system

```bash
./scripts/start.sh
```

The first run downloads the PostgreSQL and Ubuntu images and builds the application image (a few minutes). It ends with:

```
Connection OK
Table 'students' is ready
[start] System is up and running. Try: ./sis help
```

Check everything:

```bash
./scripts/status.sh
./sis list
```

## 8. Image on Docker Hub

The application image is public on Docker Hub:

```bash
docker pull omerbezlekfbu/sis-project-app:v1.0
docker run --rm omerbezlekfbu/sis-project-app:v1.0 version
```

`start.sh` builds the same image locally from the `Dockerfile`, so pulling it is not required.

## 9. Uninstall

```bash
./scripts/reset.sh --yes --all   # removes containers, network, volume and image
```

## Troubleshooting

| Problem | Solution |
|---|---|
| `permission denied ... docker.sock` | Add yourself to the `docker` group (step 3) and reopen the terminal |
| `Docker daemon is not running` | `sudo service docker start` (WSL) |
| `PostgreSQL was not ready within 30s` | Increase `DB_READY_TIMEOUT` in `.env`, check `docker logs sis-db` |
| `password authentication failed` | The volume was created with an older password. Run `./scripts/reset.sh` (deletes data) or put the old password back in `.env` |
| `database is not running` from `./sis` | Run `./scripts/start.sh` first |
