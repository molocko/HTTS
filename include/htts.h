#pragma once
// IDKK
#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include<iostream>
#include<vector>
#include<array>
#include <winsock2.h>

#define LOCALHOST {{127, 0, 0, 1}}



class htts {
	// IDKK
	private: htts() = delete;
	public: htts(const std::array<char, 4>&,short);
	//public: htts(std::string);
	public: void wire();
	public: void read(char*,size_t);
	public: void write(const std::string&);
	public: void kill(SOCKET);
	public: void close(SOCKET);

	// IDKK
	public: SOCKET context();
	public: void context(SOCKET client);


	
	//public: vector<std::string> paths();


	private: void init();
	private: std::array<char,4> ip;
	private: unsigned short port;
	private: SOCKET server = INVALID_SOCKET;
	private: SOCKET current = INVALID_SOCKET;
	// IDKKK
	private: SOCKET clients[128];

	public: ~htts();
	
};