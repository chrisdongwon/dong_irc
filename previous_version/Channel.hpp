/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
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
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sasakuya <sasakuya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by sasakuya          #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by sasakuya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#pragma once

#include <string>
#include <vector>
#include "Client.hpp"

class Channel {

    private:

        std::string _name;
        std::string _topic; 
        std::vector<Client*> _clients;
        std::vector<std::string> _invitedNicks;

        std::vector<int> _operators; // Stores the FDs of the Channel OP/Power-Admin's Crown (@)
        bool _inviteOnly;            // Mode +i
        bool _topicRestricted;       // Mode +t
        std::string _password;       // Mode +k
        size_t _userLimit;           // Mode +l (0 means no limit)

    public:

        Channel() : _topic("") {} 
        Channel(std::string name) : _name(name), _topic("") {}
        ~Channel() {}

        // ✨ New Setters/Getters
        void setTopic(std::string topic) { _topic = topic; }
        std::string getTopic() const { return _topic; }

        void addClient(Client* client) {
            for (size_t i = 0; i < _clients.size(); i++) {
                if (_clients[i]->getFd() == client->getFd())
                    return; 
            }
            _clients.push_back(client);
        }

        void removeClient(int fd) {
            for (std::vector<Client*>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
                if ((*it)->getFd() == fd) {
                    _clients.erase(it);
                    break;
                }
            }
        }
        
        std::vector<Client*> getClients() { return _clients; }
        std::string getName() const { return _name; }

        void addInvite(std::string nick) {
            for (size_t i = 0; i < _invitedNicks.size(); i++) {
                if (_invitedNicks[i] == nick) return;
            }
            _invitedNicks.push_back(nick);
        }

        bool isInvited(std::string nick) {
            for (size_t i = 0; i < _invitedNicks.size(); i++) {
                if (_invitedNicks[i] == nick) return true;
            }
            return false;
        }

        void removeInvite(std::string nick) {
            for (std::vector<std::string>::iterator it = _invitedNicks.begin(); it != _invitedNicks.end(); ++it) {
                if (*it == nick) {
                    _invitedNicks.erase(it);
                    break;
                }
            }
        }

        bool isClientInChannel(int fd) {
            for (size_t i = 0; i < _clients.size(); i++) {
                if (_clients[i]->getFd() == fd) return true;
            }
            return false;

        }

        void addOperator(int fd) {
            for (size_t i = 0; i < _operators.size(); i++) {
                if (_operators[i] == fd) return;
            }
            _operators.push_back(fd);
        }
        
        bool isOperator(int fd) {
            for (size_t i = 0; i < _operators.size(); i++) {
                if (_operators[i] == fd) return true;
            }
            return false;
        }

        void removeOperator(int fd) {
            for (std::vector<int>::iterator it = _operators.begin(); it != _operators.end(); ++it) {
                if (*it == fd) {
                    _operators.erase(it);
                    break;
                }
            }
        }

        // ✨ NEW: Mode i Getters/Setters
        void setInviteOnly(bool mode) { _inviteOnly = mode; }
        bool isInviteOnly() const { return _inviteOnly; }

        // ✨ THE FIX: Add the remaining Mode Getters/Setters to pacify -Werror
        void setTopicRestricted(bool mode) { _topicRestricted = mode; }
        bool isTopicRestricted() const { return _topicRestricted; }

        void setPassword(std::string pass) { _password = pass; }
        std::string getPassword() const { return _password; }

        void setUserLimit(size_t limit) { _userLimit = limit; }
        size_t getUserLimit() const { return _userLimit; }
    
};
