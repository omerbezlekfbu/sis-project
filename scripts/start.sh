#!/usr/bin/env bash
#
# start.sh - Start the Student Information System
#
# 1. Creates the Docker network and volume (if they do not exist)
# 2. Starts the PostgreSQL container (if it is not running)
# 3. Waits until the database is ready (pg_isready)
# 4. Builds the application image
# 5. Runs the application container on the same network
#
# The script is idempotent: running it again does not break anything.
#
# Usage: ./scripts/start.sh

set -euo pipefail

# Project root = one level above this script's folder
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
PROJECT_ROOT="$(dirname "$SCRIPT_DIR")"

# Load environment variables from .env if it exists
ENV_FILE="$PROJECT_ROOT/.env"
if [[ -f "$ENV_FILE" ]]; then
    # shellcheck disable=SC1090
    source "$ENV_FILE"
fi

# Default configuration (can be overridden in .env)
POSTGRES_IMAGE="${POSTGRES_IMAGE:-postgres:latest}"
POSTGRES_DB="${POSTGRES_DB:-sis_db}"
POSTGRES_USER="${POSTGRES_USER:-sis_user}"
POSTGRES_PASSWORD="${POSTGRES_PASSWORD:-change_me}"
NETWORK_NAME="${NETWORK_NAME:-sis-network}"
VOLUME_NAME="${VOLUME_NAME:-sis-db-data}"
DB_CONTAINER="${DB_CONTAINER:-sis-db}"
APP_CONTAINER="${APP_CONTAINER:-sis-app}"
APP_IMAGE="${APP_IMAGE:-omerbezlekfbu/sis-project-app}"
APP_TAG="${APP_TAG:-latest}"
DB_READY_TIMEOUT="${DB_READY_TIMEOUT:-30}"

log() {
    echo "[start] $*"
}

die() {
    echo "[start] ERROR: $*" >&2
    exit 1
}

cleanup() {
    local exit_code=$?
    if [[ $exit_code -ne 0 ]]; then
        echo "[start] start.sh failed with exit code $exit_code" >&2
        echo "[start] Hint: check ./scripts/status.sh and 'docker logs $DB_CONTAINER'" >&2
    fi
}
trap cleanup EXIT

require_docker() {
    command -v docker >/dev/null 2>&1 || die "docker command not found"
    docker info >/dev/null 2>&1 || die "Docker daemon is not running"
}

create_network() {
    if docker network inspect "$NETWORK_NAME" >/dev/null 2>&1; then
        log "Network '$NETWORK_NAME' already exists"
    else
        docker network create --driver bridge "$NETWORK_NAME" >/dev/null
        log "Network '$NETWORK_NAME' created"
    fi
}

create_volume() {
    if docker volume inspect "$VOLUME_NAME" >/dev/null 2>&1; then
        log "Volume '$VOLUME_NAME' already exists"
    else
        docker volume create "$VOLUME_NAME" >/dev/null
        log "Volume '$VOLUME_NAME' created"
    fi
}

start_database() {
    local running
    running="$(docker inspect -f '{{.State.Running}}' "$DB_CONTAINER" 2>/dev/null || echo "missing")"

    case "$running" in
        true)
            log "Database container '$DB_CONTAINER' is already running"
            ;;
        false)
            docker start "$DB_CONTAINER" >/dev/null
            log "Database container '$DB_CONTAINER' started again"
            ;;
        *)
            # PostgreSQL 18+ images keep their data under /var/lib/postgresql
            docker run -d \
                --name "$DB_CONTAINER" \
                --network "$NETWORK_NAME" \
                -e POSTGRES_DB="$POSTGRES_DB" \
                -e POSTGRES_USER="$POSTGRES_USER" \
                -e POSTGRES_PASSWORD="$POSTGRES_PASSWORD" \
                -v "$VOLUME_NAME:/var/lib/postgresql" \
                "$POSTGRES_IMAGE" >/dev/null
            log "Database container '$DB_CONTAINER' created from '$POSTGRES_IMAGE'"
            ;;
    esac
}

wait_for_database() {
    log "Waiting for PostgreSQL to accept connections (timeout: ${DB_READY_TIMEOUT}s)..."
    local second
    for ((second = 1; second <= DB_READY_TIMEOUT; second++)); do
        # -h 127.0.0.1 checks the real TCP listener, not the temporary
        # server that the image runs during first-time initialization
        if docker exec "$DB_CONTAINER" \
            pg_isready -h 127.0.0.1 -U "$POSTGRES_USER" -d "$POSTGRES_DB" >/dev/null 2>&1; then
            log "PostgreSQL is ready (after ${second}s)"
            return 0
        fi
        sleep 1
    done
    die "PostgreSQL was not ready within ${DB_READY_TIMEOUT}s"
}

build_app_image() {
    log "Building application image '$APP_IMAGE:$APP_TAG'..."
    docker build -t "$APP_IMAGE:$APP_TAG" "$PROJECT_ROOT"
    log "Image '$APP_IMAGE:$APP_TAG' is ready"
}

run_app() {
    log "Running application container '$APP_CONTAINER' (database check)..."
    docker rm -f "$APP_CONTAINER" >/dev/null 2>&1 || true
    docker run --rm \
        --name "$APP_CONTAINER" \
        --network "$NETWORK_NAME" \
        -e DB_HOST="$DB_CONTAINER" \
        -e DB_PORT=5432 \
        -e DB_NAME="$POSTGRES_DB" \
        -e DB_USER="$POSTGRES_USER" \
        -e DB_PASSWORD="$POSTGRES_PASSWORD" \
        "$APP_IMAGE:$APP_TAG" check-db
}

main() {
    log "Starting Student Information System..."
    if [[ ! -f "$ENV_FILE" ]]; then
        log "No .env file found, using default values (see .env.example)"
    fi

    require_docker
    create_network
    create_volume
    start_database
    wait_for_database
    build_app_image
    run_app

    log "System is up and running."
}

main "$@"
