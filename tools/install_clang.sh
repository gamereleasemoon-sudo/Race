#!/usr/bin/env bash
set -euo pipefail

version="${LLVM_VERSION:-23}"

if [[ $EUID -eq 0 ]]; then
  privilege=()
elif command -v sudo >/dev/null 2>&1; then
  privilege=(sudo)
else
  echo "Run as root or install sudo." >&2
  exit 1
fi

if ! command -v curl >/dev/null 2>&1; then
  echo "curl is required." >&2
  exit 1
fi

source /etc/os-release
case "${ID:-}:${VERSION_CODENAME:-}" in
  debian:trixie|debian:bookworm|ubuntu:noble|ubuntu:jammy)
    distro="${VERSION_CODENAME}"
    ;;
  *)
    echo "Unsupported distribution: ${PRETTY_NAME:-unknown}." >&2
    exit 1
    ;;
esac

key_file="$(mktemp)"
trap 'rm -f "$key_file"' EXIT
curl -fsSL "https://apt.llvm.org/llvm-snapshot.gpg.key" -o "$key_file"
"${privilege[@]}" install -m 0644 "$key_file" /usr/share/keyrings/llvm-snapshot.gpg.key
repo_file="/etc/apt/sources.list.d/llvm${version}.list"
printf 'deb [signed-by=/usr/share/keyrings/llvm-snapshot.gpg.key] https://apt.llvm.org/%s/ llvm-toolchain-%s-%s main\n' \
  "$distro" "$distro" "$version" | "${privilege[@]}" tee "$repo_file" >/dev/null
"${privilege[@]}" apt-get update
"${privilege[@]}" apt-get install -y --no-install-recommends \
  "clang-${version}" "lld-${version}" "llvm-${version}" ninja-build
