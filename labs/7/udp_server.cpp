#include <iostream>
#include <arpa/inet.h> // WINAPI библиотека сокетов
#include <netinet/in.h>
#include <sys/socket.h>
#include <unistd.h>
#include <cstring>
#include <cerrno>
#include <string>

using namespace std;

// Главная функция сервера
int main()
{
	// Используем тип сокета - SOCK_DGRAM сокет датаграммы(UDP) - Передача данных в виде отдельных сообщений
	int in = socket(AF_INET, SOCK_DGRAM, 0); //Создаем сокет

	// Создаем hint сервера - "подсказка"
	sockaddr_in serverHint;
	serverHint.sin_addr.s_addr = INADDR_ANY; // Любой доступный IP на машине
	serverHint.sin_family = AF_INET; // Задаем формат адресов IPv4
	// Задаем порт
	// сконвертировав обратный порядок байтов в прямой (little to big endian)
	serverHint.sin_port = htons(54000);

	// Пытаемся привязать сокет с IP и портом
	if (::bind(in, (sockaddr*)&serverHint, sizeof(serverHint)) < 0)
	{
		cout << "Can't bind socket! " << errno << endl;
		return 1;
	}

	sockaddr_in client; // Используется для хранения информации о клиенте (port / ip address)
	socklen_t clientLength = sizeof(client); // Размер информации о клиенте
	char buf[1024];//буфер для приема инф-и

	timeval timeout{10, 0};
	setsockopt(in, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

	// Запускаем жизненный цикл
	while (true)
	{
		memset(&client, 0, clientLength); // Очистим структуру клиента
		memset(buf, 0, 1024); // Очистим буфер приема (переопределим)

		// Ждем сообщение
		int bytesIn = recvfrom(in, buf, 1024, 0, (sockaddr*)&client, &clientLength);
		if (bytesIn < 0)
		{
			if (errno == EAGAIN || errno == EWOULDBLOCK)
			{
				cout << "Timeout, server quitting" << endl;
				break;
			}
			cout << "Error receiving from client " << errno << endl;
			continue;
		}

		char clientIp[256]; // Выделяем 256 байт для конвертации адресса клиента в строку
		memset(clientIp, 0, 256); // заполняем память нулями

		// Конвертируем массив байт в символы
		inet_ntop(AF_INET, &client.sin_addr, clientIp, 256);
		// Показываем сообщение и кто его отправил
		cout << "Message recv from " << clientIp << " : " << buf << endl;

		if (string(buf) == "exit")
		{
			cout << "Exit word received, server quitting" << endl;
			break;
		}
	}

	// Закрываем socket
	close(in);
	return 0;
}