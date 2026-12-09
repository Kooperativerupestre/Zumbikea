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
        libx11-xcb-dev \
        libxdmcp-dev \
        libxext-dev \
        libxfixes-dev \
        libxcursor-dev \
        libfontenc-dev \
        libice-dev \
        libxi-dev \
        libxinerama-dev \
        libxrandr-dev \
        libxrender-dev \
        libsm-dev \
        libxau-dev \
        libxaw7-dev \
        libxcomposite-dev \
        libxdamage-dev \
        libxkbfile-dev \
        libxmu-dev \
        libxmuu-dev \
        libxpm-dev \
        libxres-dev \
        libxss-dev \
        libxt-dev \
        libxtst-dev \
        libxv-dev \
        libxxf86vm-dev \
        libxcb-glx0-dev \
        libxcb-render0-dev \
        libxcb-render-util0-dev \
        libxcb-xkb-dev \
        libxcb-icccm4-dev \
        libxcb-image0-dev \
        libxcb-keysyms1-dev \
        libxcb-randr0-dev \
        libxcb-shape0-dev \
        libxcb-sync-dev \
        libxcb-xfixes0-dev \
        libxcb-xinerama0-dev \
        libxcb-dri3-dev \
        libxcb-util-dev \
        uuid-dev \
        libxcb-cursor-dev \
        libxcb-dri2-0-dev \
        libxcb-present-dev \
        libxcb-composite0-dev \
        libxcb-ewmh-dev \
        libxcb-res0-dev \
        ninja-build \
        pipx \
        python3 \
        python3-venv \
        valgrind \
    && rm -rf /var/lib/apt/lists/*

RUN pipx install conan==2.34.0

WORKDIR /workspace

CMD ["bash"]
