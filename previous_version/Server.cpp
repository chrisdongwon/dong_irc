/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: chris won <cwon@student.42.fr>             +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by cwon              #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sasakuya <sasakuya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by sasakuya          #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by sasakuya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

bool Server::_signal = false;

Server::Server(int port, std::string password) : _port(port), _password(password) {
    _initServer();
}

Server::~Server() {
    for (size_t i = 0; i < _fds.size(); i++)
        close(_fds[i].fd);
    std::cout << "\nIRCSERV Server Closed: Thank You for Using IRCSERV ✨\n";
}

void Server::handleSignal(int signum) {
    (void)signum;
    _signal = true;
}

void Server::_initServer() {
    struct sockaddr_in serverAddr;
    int en = 1;

    _serverSocket = socket(AF_INET, SOCK_STREAM, 0);
    if (_serverSocket == -1) throw std::runtime_error("Failed to create socket");

    if (setsockopt(_serverSocket, SOL_SOCKET, SO_REUSEADDR, &en, sizeof(en)) == -1)
        throw std::runtime_error("Failed to set socket options");

    if (fcntl(_serverSocket, F_SETFL, O_NONBLOCK) == -1)
        throw std::runtime_error("Failed to set non-blocking");

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_addr.s_addr = INADDR_ANY;
    serverAddr.sin_port = htons(_port);

    if (bind(_serverSocket, (struct sockaddr *)&serverAddr, sizeof(serverAddr)) == -1)
        throw std::runtime_error("Failed to bind");
    if (listen(_serverSocket, SOMAXCONN) == -1)
        throw std::runtime_error("Failed to listen");

    struct pollfd pfd;
    pfd.fd = _serverSocket;
    pfd.events = POLLIN;
    pfd.revents = 0;
    _fds.push_back(pfd);

    std::cout << "Server successfully started on port " << _port << "!\n";
}

void Server::_acceptClient() {
    struct sockaddr_in clientAddr;
    socklen_t len = sizeof(clientAddr);
    int clientSocket = accept(_serverSocket, (struct sockaddr *)&clientAddr, &len);

    if (clientSocket == -1) return;
    if (fcntl(clientSocket, F_SETFL, O_NONBLOCK) == -1) return;

    struct pollfd pfd;
    pfd.fd = clientSocket;
    pfd.events = POLLIN;
    pfd.revents = 0;
    _fds.push_back(pfd);

    _clients.insert(std::make_pair(clientSocket, Client(clientSocket, inet_ntoa(clientAddr.sin_addr))));
    std::cout << "New Client Connected! FD: " << clientSocket << "\n";
}
