#!/usr/bin/env bash
set -euo pipefail

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
COMPOSE_FILE="${SCRIPT_DIR}/docker-compose.yml"

if [[ "${1:-}" == "--package" ]]; then
  echo "[OEF Docker] Building & packaging Linux Shipping build..."
  docker compose -f "${COMPOSE_FILE}" run --rm ue5-package-linux
else
  echo "[OEF Docker] Building OperationEuropeanFrontEditor (Linux Development)..."
  docker compose -f "${COMPOSE_FILE}" build ue5-build
  docker compose -f "${COMPOSE_FILE}" run --rm ue5-build
fi
