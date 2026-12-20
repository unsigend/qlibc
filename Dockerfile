FROM ubuntu:26.04

ARG UID=1000
ARG GID=1000

ENV DEBIAN_FRONTEND=noninteractive

# Native gcc for the container's own platform. The amd64 image also gets
# gcc-multilib so it can build i386 (-m32). Started by make docker, which
# picks the platform from ARCH (aarch64: arm64, x86_64 and i386: amd64).
RUN apt-get update && apt-get install -y --no-install-recommends \
        build-essential clang clang-format gdb \
        python3 cloc bear git ca-certificates \
    && if [ "$(dpkg --print-architecture)" = amd64 ]; then \
        apt-get install -y --no-install-recommends gcc-multilib; \
    fi \
    && rm -rf /var/lib/apt/lists/*

RUN userdel -r ubuntu 2>/dev/null || true \
    && groupadd -o -g $GID qlibc \
    && useradd -o -m -u $UID -g $GID -s /bin/bash qlibc

USER qlibc
WORKDIR /qlibc
CMD ["bash"]
