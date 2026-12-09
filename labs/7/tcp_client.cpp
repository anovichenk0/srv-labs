#include <iostream>
#include <string>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>

using namespace std;

int main()
{
	string ipAddress = "127.0.0.1";
	int port = 54000;

	int sock = socket(AF_INET, SOCK_STREAM, 0);
	if (sock < 0)
	{
		cerr << "Can't create socket, Err #" << errno << endl;
		return 1;
	}

	sockaddr_in hint;
	hint.sin_family = AF_INET;
	hint.sin_port = htons(port);
	inet_pton(AF_INET, ipAddress.c_str(), &hint.sin_addr);

	int connResult = connect(sock, (sockaddr*)&hint, sizeof(hint));
	if (connResult < 0)
	{
		cerr << "Can't connect to server, Err #" << errno << endl;
		close(sock);
		return 1;
	}

	char buf[4096];
	string userInput;

	do
	{
		cout << "> ";
		getline(cin, userInput);

		if (userInput.size() > 0)
		{
			// Send the text
			int sendResult = send(sock, userInput.c_str(), userInput.size() + 1, 0);
			if (sendResult >= 0)
			{
				memset(buf, 0, 4096);
				int bytesReceived = recv(sock, buf, 4096, 0);
				if (bytesReceived > 0)
				{
					cout << "SERVER> " << string(buf, 0, bytesReceived) << endl;
				}
			}
		}

		if (userInput == "exit")
		{
			break;
		}

	} while (userInput.size() > 0);

	close(sock);
	return 0;
}