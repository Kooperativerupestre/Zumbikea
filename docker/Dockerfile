FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
ENV PATH="/root/.local/bin:${PATH}"

RUN apt-get update \
    && apt-get install --yes --no-install-recommends \
        build-essential \
        clang \
        cmake \
        git \
        libgl1-mesa-dev \
        libudev-dev \
        libx11-dev \
        libxcursor-dev \
        libxi-dev \
        libxinerama-dev \
        libxrandr-dev \
        libxrender-dev \
        ninja-build \
        pipx \
        python3 \
        python3-venv \
        valgrind \
    && rm -rf /var/lib/apt/lists/*

RUN pipx install conan==2.34.0

WORKDIR /workspace

CMD ["bash"]
