# Stage 1: Build the C++ application
FROM debian:bookworm AS builder

RUN apt-get update && apt-get install -y \
    build-essential \
    cmake \
    git \
    ca-certificates \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /src

COPY CMakeLists.txt .
COPY src ./src

RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release \
    && cmake --build build --parallel 2

# Stage 2: Run the application
FROM debian:bookworm-slim

WORKDIR /app

COPY --from=builder /src/build/devops_app /usr/local/bin/devops_app

ENV APP_PORT=8080
ENV APP_SERVER_NAME=app-server

EXPOSE 8080

USER 10001:10001

ENTRYPOINT ["/usr/local/bin/devops_app"]
