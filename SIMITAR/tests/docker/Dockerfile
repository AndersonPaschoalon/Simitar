# Clean installation of SIMITAR, following the installation guide of the
# README (Steps 1 to 6) on a fresh Ubuntu 24.04. It clones the branch
# given by BRANCH from GitHub, so it checks what was pushed, not the local
# working tree. Build and run it from this directory:
#   docker build -t simitar-check --build-arg BRANCH=master .
#   docker run --rm --cap-add NET_ADMIN --cap-add NET_RAW simitar-check \
#       bash tests/docker/engines-check.sh
FROM ubuntu:24.04
ENV DEBIAN_FRONTEND=noninteractive
# what a fresh host already has: git, curl, sudo, and a regular user
RUN apt-get update && apt-get install -y git curl ca-certificates sudo \
 && echo "ubuntu ALL=(ALL) NOPASSWD:ALL" > /etc/sudoers.d/ubuntu
USER ubuntu
WORKDIR /home/ubuntu
ARG BRANCH=master
# Step 1: clone
RUN git clone -b ${BRANCH} https://github.com/AndersonPaschoalon/Simitar
WORKDIR /home/ubuntu/Simitar/SIMITAR
# Step 2: system packages
RUN sudo apt-get update && xargs -a apt-packages.txt sudo -E apt-get install -y
# Step 3: uv
RUN curl -LsSf https://astral.sh/uv/install.sh | sh
ENV PATH=/home/ubuntu/.local/bin:$PATH
# Step 4: build
RUN cmake -S . -B build && cmake --build build -j
# Steps 5 and 6: workspace variables, unit tests, sniffer environment
RUN bash -c 'set -e; source data/config/simitar-workspace-config.sh; \
    unity-tests; uv run sniffer/sniffer-cli.py --help > /dev/null'
