/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Cycle.cpp                                          :+:      :+:    :+:   */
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
/*   Cycle.cpp                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sasakuya <sasakuya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by sasakuya          #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by sasakuya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"



// ---------------------------------------------------------
// 1. ROUTINE CYCLE: broadcastToChannel
// ---------------------------------------------------------
void Server::broadcastToChannel(std::string message, int senderFd, std::string channelName) {

    if (_channels.find(channelName) == _channels.end())
        return;

    std::vector<Client*> clients = _channels[channelName].getClients();
    
    // The 'message' already contains the :newNick!user@ip prefix from _receiveData!
    for (size_t i = 0; i < clients.size(); i++) {

        if (clients[i]->getFd() != senderFd) {
            send(clients[i]->getFd(), message.c_str(), message.length(), 0);
        }

    }

}



// ---------------------------------------------------------
// 2. ROUTINE CYCLE: _removeClient
// ---------------------------------------------------------
void Server::_removeClient(int fd) {

    // 1. Fetch the Nickname before we delete them!
    std::string leavingNick = _clients[fd].getNickname();
    std::cout << "[SERVER] Client FD " << fd << " (" << leavingNick << ") disconnected.\n";

    // 2. Build the strict QUIT message to tell everyone else they left
    std::string quitMsg = ":" + leavingNick + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd() + " QUIT :Client disconnected\r\n";

    // 3. Remove them from all channels AND broadcast the QUIT message
    for (std::map<std::string, Channel>::iterator it = _channels.begin(); it != _channels.end(); ++it) {

        // Check if the user is actually in this channel before broadcasting
        std::vector<Client*> chanClients = it->second.getClients();

        bool inChannel = false;

        for (size_t i = 0; i < chanClients.size(); i++) {
            if (chanClients[i]->getFd() == fd) {
                inChannel = true; 
                break;
            }
        }
        
        if (inChannel) {
            broadcastToChannel(quitMsg, fd, it->first); // Broadcast the Nickname!
            it->second.removeClient(fd);                // Erase them from the room
        }

    }

    // 4. Now it is safe to close the socket and erase the Client object entirely
    close(fd);
    _clients.erase(fd);
    
    for (std::vector<struct pollfd>::iterator it = _fds.begin(); it != _fds.end(); ++it) {

        if (it->fd == fd) {
            _fds.erase(it);
            break;
        }

    }

}



// ---------------------------------------------------------
// 3. ROUTINE CYCLE: run
// ---------------------------------------------------------
void Server::run() {

    while (!_signal) {

        if (poll(&_fds[0], _fds.size(), -1) == -1 && !_signal)
            throw std::runtime_error("Poll failed");

        // Iterate backwards to safely handle erasures during the loop
        for (int i = _fds.size() - 1; i >= 0; i--) { 
            if (_fds[i].revents & POLLIN) {
                if (_fds[i].fd == _serverSocket)
                    _acceptClient();
                else
                    _receiveData(_fds[i].fd);
            }
        }

    }

}
