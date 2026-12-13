gcc -Wall src/main.c -o build/autoClicker $(pkg-config --cflags --libs libevdev)
