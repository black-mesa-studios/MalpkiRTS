build:
    g++ client.cpp -o client
    g++ server.cpp -o server
update_dep:
    mkdir ./dep/
    rm -rf ./dep/*
    git clone https://github.com/raysan5/raylib.git ./dep/