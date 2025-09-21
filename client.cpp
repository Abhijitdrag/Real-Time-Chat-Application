#include <iostream>
#include <string.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <stdlib.h>
#include <unistd.h>
#include <netdb.h>

using namespace std;

int main()
{

    int client;
    int portNum = 1500; // NOTE that the port number is same for both client and server
    bool isExit = false;
    int bufsize = 1024;
    char buffer[bufsize];
    // Use localhost for local testing. Change to server's IP if running on different machines.
    const char *ip = "127.0.0.1";

    struct sockaddr_in server_addr;

    client = socket(AF_INET, SOCK_STREAM, 0);

    if (client < 0)
    {
        cout << "\nError establishing socket..." << endl;
        exit(1);
    }

    cout << "\n=> Socket client has been created..." << endl;

    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(portNum);
    server_addr.sin_addr.s_addr = inet_addr(ip);

    if (connect(client, (struct sockaddr *)&server_addr, sizeof(server_addr)) == 0)
        cout << "=> Connection to the server port number: " << portNum << endl;

    cout << "=> Awaiting confirmation from the server..." << endl; // line 40
    recv(client, buffer, bufsize, 0);
    cout << "=> Connection confirmed, you are good to go...";

    cout << "\n\n=> Enter # to end the connection\n"
         << endl;

    do
    {
        cout << "Client: ";
        cin.getline(buffer, bufsize);
        int sent = send(client, buffer, strlen(buffer), 0);
        if (buffer[0] == '#')
        {
            isExit = true;
        }

        cout << "Server: ";
        int received = recv(client, buffer, bufsize, 0);
        if (received > 0)
        {
            buffer[received] = '\0';
            cout << buffer << endl;
            if (buffer[0] == '#')
            {
                isExit = true;
            }
        }
    } while (!isExit);

    cout << "\n=> Connection terminated.\nGoodbye...\n";

    close(client);
    return 0;
}