/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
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
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sasakuya <sasakuya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by sasakuya          #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by sasakuya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>

class Client {

    private:

        int         _fd;
        std::string _ipAdd;
        std::string _nickname;
        std::string _username;
        std::string _buffer;
    
    public:

        Client() : _fd(-1), _nickname("Guest") {} // Default nick
        Client(int fd, std::string ip) : _fd(fd), _ipAdd(ip), _nickname("Guest"), _username("") {}
        
        // Setters and Getters
        void setNickname(std::string nick) { _nickname = nick; }
        std::string getNickname() const { return _nickname; }
        void setBuffer(std::string str) { _buffer = str; }
        
        int getFd() const { return _fd; }
        std::string getBuffer() const { return _buffer; }
        void appendBuffer(std::string str) { _buffer += str; }
        void clearBuffer() { _buffer.clear(); }

        std::string getIpAdd() const { return _ipAdd; }

        void setUsername(std::string user) { _username = user; }
        std::string getUsername() const { return _username; }

};
