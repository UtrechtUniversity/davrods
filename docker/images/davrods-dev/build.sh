#!/bin/sh
export DOCKER_SCAN_SUGGEST=false
docker build . -t "ghcr.io/utrechtuniversity/davrods-dev:5.1.0_1.6.0" "$@"
