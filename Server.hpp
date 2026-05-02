/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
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
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sasakuya <sasakuya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by sasakuya          #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by sasakuya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <iostream>
#include <vector>
#include <map>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <fcntl.h>
#include <poll.h>
#include <csignal>
#include <cstdlib>
#include <cstring>
#include "Client.hpp"
#include "Channel.hpp"

class Server {
    
    private:

        int                             _port;
        std::string                     _password;
        int                             _serverSocket;
        static bool                     _signal;
        std::vector<struct pollfd>      _fds;
        std::map<int, Client>           _clients;
        std::map<std::string, Channel>  _channels; // The map of rooms

        // Internal helper methods
        void _initServer();
        void _acceptClient();
        void _receiveData(int fd);
        void _removeClient(int fd);

        // This must be here so the linker can find it!
        void broadcastToChannel(std::string message, int senderFd, std::string channelName);

    public:

        Server(int port, std::string password);
        ~Server();

        void run();
        static void handleSignal(int signum);
};
