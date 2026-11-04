#pragma comment(lib, "ws2_32.lib")
#include <iostream>
#include <winsock2.h>

#pragma warning(disable: 4996)

int main(int argc, char* argv[])
{
	//WSAStartup
	WSAData wsaData;
	WORD DLLVersion = MAKEWORD(2, 1);
	if (WSAStartup(DLLVersion, &wsaData) != 0)
	{
		std::cout << "Error" << std::endl;
		std::exit(1);
	}

	SOCKADDR_IN addr;
	int sizeofaddr = sizeof(addr);
	addr.sin_addr.s_addr = inet_addr("0.0.0.0");
	addr.sin_port = htons(1111);
	addr.sin_family = AF_INET;

	SOCKET sListen = socket(AF_INET, SOCK_STREAM, NULL);
	bind(sListen, (SOCKADDR*)&addr, sizeof(addr));
	listen(sListen, SOMAXCONN);

	SOCKET newConnection;
	newConnection = accept(sListen, (SOCKADDR*)&addr, &sizeofaddr);

	if (newConnection == 0)
	{
		std::cout << "Error #2" << std::endl;
	}
	else
	{
		std::cout << "Client connected!" << std::endl; 
		char msg[256] = "Hello, my client, it's my first network programm\n";
		send(newConnection, msg, sizeof(msg), NULL);
	}
	
	system("pause");
	return 0;
}