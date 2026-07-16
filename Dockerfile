FROM ubuntu:22.04

RUN apt-get update && apt-get install -y \
    cmake \
    g++ \
    libpqxx-dev \
    libcpp-httplib-dev \
    nlohmann-json3-dev \
    postgresql-client \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

RUN mkdir -p build && cd build && cmake .. && make -j$(nproc)

EXPOSE 8081

CMD ["/app/build/habit_app"]