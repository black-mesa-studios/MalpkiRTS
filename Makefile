build:
	g++ client.cpp -I./dep/raylib/src -L./dep/raylib/src -lraylib -o client
	g++ server.cpp -o server
build_client:
	g++ client.cpp -I./dep/raylib/src -L./dep/raylib/src -lraylib -o client
build_server:
	g++ server.cpp -o server
update_dep:
	mkdir -p ./dep/
	rm -rf ./dep/*
	git clone https://github.com/raysan5/raylib.git ./dep/raylib/
run:
	./client
