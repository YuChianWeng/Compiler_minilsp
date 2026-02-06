#!/bin/bash


bison -d -o parser.tab.c parser.y
flex -o scanner.lex.c scanner.l
g++ -c parser.tab.c -o parser.tab.o
g++ -c scanner.lex.c -o scanner.lex.o
g++ parser.tab.o scanner.lex.o -o final_project 