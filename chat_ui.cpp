#define _WINSOCK_DEPRECATED_NO_WARNINGS
#include <iostream> 
#include <stdlib.h>
#include <cstdio> 
#include <cstring>
#include <conio.h>                      // для работы с вводом и выводом в терминал (_getch())
#include <winsock2.h>                   // заголовочный файл содержащий актуальные реализации функций для работы с сокетами
#pragma comment(lib, "WS2_32.lib")      // директива для прилинкования к приложению динамическую библиотеку ядра ОС

#define SERVER_PORT 5000
char delim[] = "$";                     // значок разделения параметров с строке запроса
// i  am a commm
int send_recv(char* serv_num, int port_num, char* message, char* answer);                           // функция отпарвки на сервер строки с запросом и получения ответа
int send_example(char* serv_num, int port_num, char* message);                                      // функция отправки на сервер строки с запросом без получения ответа
int chat_refresh(char* serv_num, int port_num, char* login, char* password, char* chat_name);       // функция которая отправляет запрос на обновление
                                                                                                    // определенного чата от определенного пользователя
int chat_last_messages(char* serv_num, int port_num, char* login, char* password, char* chat_name); // функция запроса истории собщений в чате

int main()
{
    char s[100] = "chat_new_message$";                                  //uliana$123$gropT$helloo
    char s1[100] = "chat_create$";                                      //uliana$123$gropT
    char s2[100] = "chat_refresh$";                                     //shasha$345$gropT
    char s3[100] = "chat_list$";                                        //shasha$345
    char s4[100] = "user_registration$";                                //lena$456
    char s5[100] = "chat_last_messages$";                               //shasha$345$gropT

    char curr_log[20] = "", curr_psw[20] = "1", curr_psw2[20] = "2", serv_num[20] = "", curr_chat_name[20], curr_msg[100];
    char buffer[2048] = "", private_ch[5] = "", yes[]="yes", no[]="no", name_partic[20]="";
    int port_num = 0, option1, option2;

    std::cout << std::endl;
    std::cout << std::endl;
    std::cout << "              CONSOLE CHAT v2.0              " << std::endl;
    std::cout << std::endl;                                                             // начало
    std::cout << "   The program provides the ability to exchange text messages between clients via a TCP/IP connection" << std::endl;
    std::cout << "   Authors: Kustova Uliana, Smirnova Ksenia, Pisarevskaya Liubov" << std::endl;
    std::cout << "   Press any key to continue..." << std::endl;

    _getch();

    while (1) {
        system("cls");
        std::cout << std::endl;
        std::cout << "   Enter server you want to connect to(127.0.0.1): ";                                       // ввод ip адреса к которому подключаеся
        std::cin.getline(serv_num, 20);
        std::cout << "   Enter port you want to connect to(5000): ";                                              // ввод порта по которому подключаемся
        std::cin >> port_num;
        std::cin.ignore();                                                              // удаляем enter из потока который читает getline
        while (1) {
            system("cls");                                                              // очистка терминала
            std::cout << std::endl;
            std::cout << "   MAIN MENU" << std::endl;
            std::cout << std::endl;
            std::cout << "   Log in or sign up?" << std::endl;                             // меню выбора
            std::cout << "   Enter 0 to return: " << std::endl;
            std::cout << "   Enter 1 to Login: " << std::endl;
            std::cout << "   Enter 2 to Sign up: " << std::endl;
            std::cout << "   Enter: ";
            std::cin >> option1;                                                        // вводскакого то числа из меню
            if (option1 == 0) {                                                         // выход
                std::cin.ignore();
                break;
            }
            if (option1 > 2) {                                                          // проверка на дурака
                std::cout << "   Err enter only 0, 1 or 2: " << std::endl;
                system("pause");
                std::cin.ignore();
                break;
            }
            std::cin.ignore();
            if (option1 == 2) {                                                         // регистрация
                while (strcmp(curr_psw, curr_psw2) != 0) {
                    system("cls");
                    std::cout << std::endl;
                    std::cout << "   REGISTRATION" << std::endl;
                    std::cout << std::endl;
                    std::cout << "   Enter login: ";                                       // ввод логина и пароля 
                    std::cin.getline(curr_log, 20);
                    std::cout << "   Enter password: ";
                    std::cin.getline(curr_psw, 20);
                    std::cout << "   Enter password again: ";
                    std::cin.getline(curr_psw2, 20);
                    if (strcmp(curr_psw, curr_psw2) != 0) {                             // проверка паролей на совпадение
                        std::cout << "   Passwords must be the same." << std::endl;
                        system("pause");
                    }
                }
                char cr_s4[100] = "";                                                   // составление строки через strcpy_s вида user_registration$lena$456 
                                                                                        // для отправки данных на сервер для записи новго пользователя
                strcpy_s(cr_s4, s4);                                                    // копируем начало строки запроса
                strcat_s(cr_s4, curr_log);                                              // копируем логин
                strcat_s(cr_s4, delim);                                                 // разделитьель
                strcat_s(cr_s4, curr_psw);                                              //копируем пароль
                send_recv(serv_num, port_num, cr_s4, buffer);                           //вызов функции
            }
            else {
                while (1) {
                    system("cls");
                    std::cout << std::endl;
                    std::cout << "   AUTHORIZATION" << std::endl;
                    std::cout << std::endl;
                    std::cout << "   Enter login: ";                                       // авторизация
                    std::cin.getline(curr_log, 20);
                    std::cout << "   Enter password: ";
                    std::cin.getline(curr_psw, 20);
                    while (1) {
                        system("cls");
                        std::cout << std::endl;
                        std::cout << "   MENU" << std::endl;
                        std::cout << std::endl;                                                  // меню выбора 
                        std::cout << "   Enter 0 to return: " << std::endl;
                        std::cout << "   Enter 1 to chreate new chat: " << std::endl;      // создать новый чат
                        std::cout << "   Enter 2 to show chat list: " << std::endl;        // показать список чатов
                        std::cout << "   Enter: ";
                        std::cin >> option2;
                        std::cin.ignore();
                        if (option2 == 0) {
                            break;
                        }
                        if (option2 > 2) {                                              // проверка на дурака
                            std::cout << "   Err enter only 0, 1 or 2: " << std::endl;
                            system("pause");
                            //std::cin.ignore();
                            break;
                        }
                        if (option2 == 1) {
                            bool flag_private = false;                                  // флаг приватности для создания лс
                            std::cout << std::endl;
                            std::cout << "   CHAT CREATION" << std::endl;
                            std::cout << std::endl;
                            std::cout << "   Enter name for new chat: ";
                            std::cin.getline(curr_chat_name, 20);
                            std::cout << "   Private?(enter yes or no): ";
                            std::cin.getline(private_ch, 5);
                            if (strcmp(private_ch, yes) == 0) {                         // если создаем лс то меняем флаг приватности на true 
                                flag_private = true;
                                std::cout << "   Enter name of second participant: ";      //ввод имени второго учасника
                                std::cin.getline(name_partic, 20);
                            }
                            char cr_s1[100] = "";                                       // сборка общей строки для ее отправки на сервер добавления нового чата
                            strcpy_s(cr_s1, s1);
                            strcat_s(cr_s1, curr_log);
                            strcat_s(cr_s1, delim);
                            strcat_s(cr_s1, curr_psw);
                            strcat_s(cr_s1, delim);
                            strcat_s(cr_s1, curr_chat_name);                            // копируем имя чата
                            if (flag_private == true) {                                 // проверка на приватность чата и добавление парметров приватности в строку запроса
                                strcat_s(cr_s1, delim);
                                strcat_s(cr_s1, "private");
                                strcat_s(cr_s1, delim);
                                strcat_s(cr_s1, name_partic);
                            }
                            send_example(serv_num, port_num, cr_s1);                    // отправление данных на сервер
                            strcpy_s(buffer, "");                                       // очистка буффера

                        }

                        if (option2 == 2) {                                             // показать список чатов
                            system("cls");
                            std::cout << std::endl;
                            std::cout << "   CHAT LIST" << std::endl;
                            std::cout << std::endl;
                            char cr_s3[100] = "";
                            strcpy_s(cr_s3, s3);                                        // формирование запоса списка чатов для пользовтеля
                            strcat_s(cr_s3, curr_log);
                            strcat_s(cr_s3, delim);
                            strcat_s(cr_s3, curr_psw);
                            send_recv(serv_num, port_num, cr_s3, buffer);               // отправка данных на сервер и получение ответа
                            char stmp[1000];
                            strcpy_s(stmp, buffer);                                     // копируем в другой массив и потом очищаем буффер
                            strcpy_s(buffer, "");
                            int i = 1, join_ch = 0;
                            char* ptr;
                            char chat_names_list[30][30] = {}, ttt[] = "0", err[] = "-4";
                            char* token = strtok_s(stmp, delim, &ptr);                  // парсим строку которая пришла в ответ от сервера что бы вывести список чатов
                            //TODO обработать код ошибки
                            if (strcmp(token, ttt) == 0) {                              // первым символом всегда 0 - сообщение об успехе
                                token = strtok_s(NULL, delim, &ptr);
                            }
                            if (strcmp(token, err) == 0) {                              // -4 для ошибки неверного логина или пароля
                                //token = strtok_s(NULL, delim, &ptr);
                                std::cout << "   Wrong login or password.";
                                system("pause");
                                break;
                            }
                            while (token) {                                             // цикл для парсинга каждого имени чата и вывода его на экран
                                strcpy_s(chat_names_list[i], token);                    // записываем имена чатов в массив что бы каждый раз потом не запрашивать с сервера
                                std::cout << i << ": " << token << std::endl;
                                token = strtok_s(NULL, delim, &ptr);                    // парсинг в token по разделяющему значку записанному в deli
                                i++;
                            }
                            std::cout << "   Enter num of chat to join: ";                // присоединение к чату
                            std::cin >> join_ch;                                       // номер чата для присоединения
                            if ((join_ch + 1) > i ) {
                                std::cout << "   Err enter num from 1 to " << i << std::endl;
                                system("pause");
                                break;
                            }
                            std::cin.ignore();
                            system("cls");
                            std::cout << "   Chat: <<< " << chat_names_list[join_ch] << " >>> (tap arrow: UP - write message, DOWN - chat refresh, LEFT - to return)" << std::endl;
                            std::cout << std::endl;
                            chat_last_messages(serv_num, port_num, curr_log, curr_psw, chat_names_list[join_ch]); // запрос истории сообщений в чате
                            while (1) {
                                int i_input;
                                i_input = _getch();                                     // для чтения одного символа с клавиатуры
                                std::cin.clear();
                                if (i_input == 75) {                                    // left arrow выход на предыдущий экран
                                    break;
                                }
                                switch (i_input) {
                                case 72: {                                              // up arrow для написания сообщения в чат
                                    std::cout << "   You: ";
                                    std::cin.getline(curr_msg, 100);
                                    std::cin.clear();
                                    chat_refresh(serv_num, port_num, curr_log, curr_psw, chat_names_list[join_ch]); // обновление чата на наличие новых сообщений
                                    char cr_s[100] = "";
                                    strcpy_s(cr_s, s);                                  //chat_new_message$
                                    strcat_s(cr_s, curr_log);
                                    strcat_s(cr_s, delim);
                                    strcat_s(cr_s, curr_psw);
                                    strcat_s(cr_s, delim);
                                    strcat_s(cr_s, chat_names_list[join_ch]);           // копируем имя чата которм надо обновить сообщения
                                    strcat_s(cr_s, delim);
                                    strcat_s(cr_s, curr_msg);                           // копируем сообщение пользователя
                                    strcpy_s(buffer, "");
                                    send_example(serv_num, port_num, cr_s);             // отправляем запос сновым сообщением на сервер
                                    break;
                                }
                                case 80: {                                              //down arrow
                                    chat_refresh(serv_num, port_num, curr_log, curr_psw, chat_names_list[join_ch]);
                                    break;
                                }
                                }
                            }
                        }
                    }
                }
            }
        }
    }
    return 0;
}

int send_recv(char* serv_num, int port_num, char* message, char* answer) {                      // функция отправки запроса на сервер и получения ответа
    SOCKET server;                                                                              // переменная для 
    WSADATA WSAData;                                                                            // переменная для 
    WSAStartup(MAKEWORD(2, 0), &WSAData);                                                       // инициализация библиотеки Winsock
    if ((server = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {                         // создание tcp-сокета и проверка на созданность
        std::cout << "Socket creation failed with error: " << WSAGetLastError() << std::endl;
    }
    SOCKADDR_IN addr;                                                                           // содержит в себе инфу о сетевом адресе
                                                                                                  //(настройка адреса сервера)
    addr.sin_addr.s_addr = inet_addr(serv_num);                                                 // преобразование строки ip-адреса в числовое представление 
    addr.sin_family = AF_INET;                                                                  // использование протокола ipv4
    addr.sin_port = htons(port_num);                                                            // преобразование номера порта из хостового порядка байтов в сетевой порядок байтов
    if (connect(server, (SOCKADDR*)&addr, sizeof(addr)) == SOCKET_ERROR) {                      // подключение к серверу и проверка на корректное подключение
        std::cout << "Server connection failed with error: " << WSAGetLastError() << std::endl;
        closesocket(server);                                                                    // закрываем сокет в случае ошибки и выходим
        return -1;                                                                              // и возвращаем ошибку
    }
    if (send(server, message, 100, 0) == SOCKET_ERROR) {                                        // отправка сообщения на сервер с данными переданными в функцию и строкой запроса
        std::cout << "send failed with error: " << WSAGetLastError() << std::endl;
        closesocket(server);
        return -1;
    }
    if (recv(server, answer, 1024, 0) == SOCKET_ERROR) {                                        // получение ответа от сервера
        std::cout << "recv function failed with error: " << WSAGetLastError() << std::endl;
        closesocket(server);
        return -1;
    }
    closesocket(server);                                                                        // закрываем сокет
    return 0;
}

int send_example(char* serv_num, int port_num, char* message) {                                 // функция отправки на сервер строки с запросом без получения ответа
    SOCKET server;
    WSADATA WSAData;
    WSAStartup(MAKEWORD(2, 0), &WSAData);
    if ((server = socket(AF_INET, SOCK_STREAM, 0)) == INVALID_SOCKET) {
        std::cout << "Socket creation failed with error: " << WSAGetLastError() << std::endl;
    }
    SOCKADDR_IN addr;
    addr.sin_addr.s_addr = inet_addr(serv_num);
    addr.sin_family = AF_INET;
    addr.sin_port = htons(port_num);
    if (connect(server, (SOCKADDR*)&addr, sizeof(addr)) == SOCKET_ERROR) {
        std::cout << "Server connection failed with error: " << WSAGetLastError() << std::endl;
        closesocket(server);
        return -1;
    }
    if (send(server, message, 100, 0) == SOCKET_ERROR) {
        std::cout << "send failed with error: " << WSAGetLastError() << std::endl;
        closesocket(server);
        return -1;
    }
    closesocket(server);
    return 0;
}

int chat_refresh(char* serv_num, int port_num, char* login, char* password, char* chat_name) {
    char cr_s2_refresh[100] = "";
    char s2[100] = "chat_refresh$";
    char buffer[1024] = "";
    strcpy_s(cr_s2_refresh, s2);
    strcat_s(cr_s2_refresh, login);
    strcat_s(cr_s2_refresh, delim);
    strcat_s(cr_s2_refresh, password);
    strcat_s(cr_s2_refresh, delim);
    strcat_s(cr_s2_refresh, chat_name);
    send_recv(serv_num, port_num, cr_s2_refresh, buffer);
    char* ptr1;
    char* token1 = strtok_s(buffer, delim, &ptr1);//TODO обработать код ошибки   
    char ttt[] = "0";
    if (strcmp(token1, ttt) == 0) {
        token1 = strtok_s(NULL, delim, &ptr1);
    }
    else {
        return 0;
    }
    while (token1) {       
        std::cout << token1 << std::endl;
        token1 = strtok_s(NULL, delim, &ptr1);
    }
    return 0;
}

int chat_last_messages(char* serv_num, int port_num, char* login, char* password, char* chat_name) {
    char cr_s5_refresh[100] = "";                           // буфер для формирования запроса
    char s5[100] = "chat_last_messages$";
    char buffer[1024] = "";                                 // буфер для получения ответа от сервера
    strcpy_s(cr_s5_refresh, s5);                            // копируем начало строки запроса
    strcat_s(cr_s5_refresh, login);                         // добавляем логин
    strcat_s(cr_s5_refresh, delim);                         // разделитель
    strcat_s(cr_s5_refresh, password);                      // пароль
    strcat_s(cr_s5_refresh, delim);
    strcat_s(cr_s5_refresh, chat_name);                     // добавляем имя чата
    send_recv(serv_num, port_num, cr_s5_refresh, buffer);   // отправляем запрос на сервер и получаем ответ
    char* ptr1;
    char* token1 = strtok_s(buffer, delim, &ptr1);//TODO обработать код ошибки   
    char ttt[] = "0";
    if (strcmp(token1, ttt) == 0) {                         // проверяем на успех работы сервера
        token1 = strtok_s(NULL, delim, &ptr1);
    }
    else {
        return 0;
    }
    while (token1) {
        std::cout << "   " << token1 << std::endl;
        token1 = strtok_s(NULL, delim, &ptr1);              // переход к следующему сообщению
    }
    return 0;
}


