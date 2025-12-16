#include "htts.h"
//#include <winsock2.h>
#include <ws2tcpip.h>
#include <string>
//#define httsdbg


//htts::htts() {
//	
//}
htts::htts(const std::array<char, 4> &ip, short port) : ip(ip),port(port) {
	//for (char c : ip) {
	//	std::cout << c << std::endl;
	//}
	init();
}
//htts::htts(std::string) {
//
//}

void htts::init() {
	#ifdef HTTSDBG
	std::cout << "init() start" << std::endl;
	#endif

	WSADATA wsad;
	if (WSAStartup(MAKEWORD(2, 2), &wsad) != 0) std::cout << "WSAD";
	////
	//std::string temp = (std::to_string((int)ip[0]) +"." + std::to_string((int)ip[1]) + "." + std::to_string((int)ip[2]) + "." + std::to_string((int)ip[3])).data();
	//std::cout << temp;
	///
	sockaddr_in sa;
	ZeroMemory(&sa,sizeof(sa));
	sa.sin_family = AF_INET;
	//sa.sin_addr.s_addr = inet_addr("127.0.0.1");
	//WSAStringToAddress
	sa.sin_addr.s_addr = inet_addr((std::to_string((int)ip[0]) + "." + std::to_string((int)ip[1]) + "." + std::to_string((int)ip[2]) + "." + std::to_string((int)ip[3])).data());
	sa.sin_port = htons(port);

	server = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);
	if (server == INVALID_SOCKET) std::cout << "SOCKET";
	 
	if (bind(server, (sockaddr*)&sa, sizeof(sa)) == SOCKET_ERROR) std::cout << ip[0]<<"." << ip[1] << "." << ip[2] << "." << ip[3] << ":"<<port;

	// IDKK
	listen(server, SOMAXCONN);

	#ifdef HTTSDBG
	std::cout << "init() end"<<std::endl;
	#endif

}

void htts::wire() {
	#ifdef HTTSDBG
	std::cout << "wire() start" << std::endl;
	#endif

	current = accept(server, NULL, NULL);

	#ifdef HTTSDBG
	std::cout << "wire() end" << std::endl;
	#endif
}

//void htts::read(std::string &buffer) {
//	#ifdef HTTSDBG
//	std::cout << "read() start" << std::endl;
//	#endif
//
//	recv(current,buffer.data(),512,0);
//
//	#ifdef HTTSDBG
//	std::cout << "read() end" << std::endl;
//	#endif
//}

void htts::read(char *buffer, size_t size) {
#ifdef HTTSDBG
	std::cout << "read() start" << std::endl;
#endif

	unsigned short passed;
	// IDKK
	passed = recv(current, buffer, size, 0);
	//std::cout << "SIZE [" << passed << "]\n";
	//int temp1 = recv(current, temp, 1, 0);
	
	//std::cout<<temp1 <<"\nCOUT - \n"<< (int)temp[0];

#ifdef HTTSDBG
	std::cout << "READED " << passed << " BYTES" << std::endl;
	std::cout << "read() end" << std::endl;
#endif
}

void htts::write(const std::string& buffer) {
	send(current,buffer.data(), buffer.size()-4, 0);
}

// IDKKKKKK
void htts::kill(SOCKET client) {
	//shutdown(client,1);
	shutdown(current, 1);
}
// IDKKK
void htts::close(SOCKET client) {
	//shutdown(client,1);
	closesocket(current);
}


/// <summary>
////
/// </summary>
htts::~htts() {
	closesocket(current);
	WSACleanup();
}
