#include <iostream>
#include <arpa/inet.h>
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cerrno>
#include <string>

using namespace std;

int main()
{
	// Создаем hint сервера
	sockaddr_in server;
	server.sin_family = AF_INET; // AF_INET = IPv4 addresses
	server.sin_port = htons(54000); // Задаем порт
	//Задаем ip локальной машины.
	// Ф-ия преобразует строку ip в массив байт
	inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

	// Создаем сокет с типом данных SOCK_DGRAM
	int out = socket(AF_INET, SOCK_DGRAM, 0);

	string msg = "";
	while (true)
	{
		msg.clear();
		cin >> msg; //читаем из консоли
		if (cin.fail())
		{
			break;
		}
		//Отправляем сообщение
		int sendOk = sendto(out, msg.c_str(), msg.size() + 1, 0, (sockaddr*)&server, sizeof(server));
		if (sendOk < 0)
		{
			cout << "That didn't work! " << errno << endl;
		}

		if (msg == "exit")
		{
			break;
		}
	}
	// Закрываем сокет
	close(out);
	return 0;
}