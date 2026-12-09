#include <iostream>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <unistd.h>
#include <netdb.h>
#include <cstring>
#include <cerrno>
#include <string>

using namespace std;

int main()
{
	int listening = socket(AF_INET, SOCK_STREAM, 0);
	if (listening < 0)
	{
		cerr << "Can't create a socket! Quitting" << endl;
		return 1;
	}

	sockaddr_in hint;
	hint.sin_family = AF_INET;
	hint.sin_port = htons(54000);
	hint.sin_addr.s_addr = INADDR_ANY;

	::bind(listening, (sockaddr*)&hint, sizeof(hint));

	listen(listening, SOMAXCONN);

	timeval timeout{10, 0};
	fd_set readfds;
	FD_ZERO(&readfds);
	FD_SET(listening, &readfds);
	if (select(listening + 1, &readfds, nullptr, nullptr, &timeout) <= 0)
	{
		cout << "Timeout, server quitting" << endl;
		close(listening);
		return 1;
	}

	sockaddr_in client;
	socklen_t clientSize = sizeof(client);

	int clientSocket = accept(listening, (sockaddr*)&client, &clientSize);
	if (clientSocket < 0)
	{
		cerr << "Error in accept(). Quitting" << endl;
		close(listening);
		return 1;
	}

	char host[NI_MAXHOST];
	char service[NI_MAXSERV];

	memset(host, 0, NI_MAXHOST);
	memset(service, 0, NI_MAXSERV);

	if (getnameinfo((sockaddr*)&client, sizeof(client), host, NI_MAXHOST, service, NI_MAXSERV, 0) == 0)
	{
		cout << host << " connected on port " << service << endl;
	}
	else
	{
		inet_ntop(AF_INET, &client.sin_addr, host, NI_MAXHOST);
		cout << host << " connected on port " <<
			ntohs(client.sin_port) << endl;
	}

	close(listening);

	timeout = timeval{10, 0};
	setsockopt(clientSocket, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

	char buf[4096];

	while (true)
	{
		memset(buf, 0, 4096);

		int bytesReceived = recv(clientSocket, buf, 4096, 0);
		if (bytesReceived < 0)
		{
			cerr << "Error in recv(). Quitting" << endl;
			break;
		}

		if (bytesReceived == 0)
		{
			cout << "Client disconnected " << endl;
			break;
		}

		cout << string(buf, 0, bytesReceived) << endl;
		send(clientSocket, buf, bytesReceived + 1, 0);

		if (string(buf) == "exit")
		{
			cout << "Exit word received, server quitting" << endl;
			break;
		}
	}

	close(clientSocket);
	return 0;
}