FROM ubuntu:24.04

ENV DEBIAN_FRONTEND=noninteractive
RUN apt-get update && apt-get install -y --no-install-recommends \
      g++ cmake make libpqxx-dev libpq-dev postgresql-client \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app
COPY CMakeLists.txt ./
COPY include ./include
COPY src ./src

RUN cmake -S . -B build && cmake --build build \
    && cp build/sis /usr/local/bin/sis

# Keep the container alive so the CLI can be run with docker exec
CMD ["sleep", "infinity"]
