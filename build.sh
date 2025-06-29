#!/bin/bash

rm *.out
g++ -g -Iinclude src/*.c src/*.cpp -o hello_opengl.out -lglfw -lGL -lm
