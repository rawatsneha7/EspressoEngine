# Builds and runs the EspressoEngine C++ REST server (used for Render deployment).
FROM ubuntu:24.04 AS build
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends build-essential cmake libcurl4-openssl-dev libssl-dev nlohmann-json3-dev libasio-dev && rm -rf /var/lib/apt/lists/*
WORKDIR /app
COPY CMakeLists.txt main.cpp ./
COPY src ./src
COPY tests ./tests
RUN cmake -S . -B build -DCMAKE_BUILD_TYPE=Release -DESPRESSO_BUILD_TESTS=OFF && cmake --build build -j2

FROM ubuntu:24.04
RUN apt-get update && DEBIAN_FRONTEND=noninteractive apt-get install -y --no-install-recommends libcurl4t64 libssl3t64 ca-certificates && rm -rf /var/lib/apt/lists/*
COPY --from=build /app/build/EspressoEngine /usr/local/bin/EspressoEngine
ENV PORT=10000
EXPOSE 10000
CMD ["EspressoEngine"]
