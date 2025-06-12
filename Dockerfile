FROM debian:bullseye

RUN apt-get update && apt-get install -y \
    g++ \
    cmake \
    make \
    git \
    && apt-get clean

COPY . /bot
WORKDIR /bot

RUN cmake -S . -B build && cmake --build build

USER nobody

ENTRYPOINT ["./build/bot"]