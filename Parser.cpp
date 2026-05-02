/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Parser.cpp                                         :+:      :+:    :+:   */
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
/*   Parser.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sasakuya <sasakuya@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/29 01:55:01 by sasakuya          #+#    #+#             */
/*   Updated: 2026/04/29 01:55:01 by sasakuya         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

void Server::_receiveData(int fd) {

    char buffer[1024];
    
    memset(buffer, 0, sizeof(buffer));
    ssize_t bytes = recv(fd, buffer, sizeof(buffer) - 1, 0);

    if (bytes <= 0) {

        _removeClient(fd);

    } else {

        _clients[fd].appendBuffer(buffer);
        
        std::string msg = _clients[fd].getBuffer(); 

        size_t pos;

        // Processing ALL complete lines ending in \r\n
        while ((pos = msg.find("\r\n")) != std::string::npos) {

            std::string line = msg.substr(0, pos); 
            msg.erase(0, pos + 2);

            if (line.find("QUIT") == 0) {
                std::cout << "[QUIT] Client FD " << fd << " sent QUIT command.\n";
                _removeClient(fd);
                return;
            }



            // ==========================================
            // 1. Handle /NICK
            // ==========================================
            if (line.find("NICK ") == 0) {

                std::string oldNick = _clients[fd].getNickname();
                std::string newNick = line.substr(5);
                
                size_t endpos = newNick.find_last_not_of(" \r\n\t");

                if (endpos != std::string::npos) {
                    newNick = newNick.substr(0, endpos + 1);
                }
                
                _clients[fd].setNickname(newNick);
                std::cout << "FD " << fd << " changed nickname to: " << newNick << "\n";
                
                if (oldNick != "Guest") {

                    std::string prefix = ":" + oldNick + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd();
                    std::string confirm = prefix + " NICK " + newNick + "\r\n";
                    send(fd, confirm.c_str(), confirm.length(), 0);

                }

            }
            


            // ==========================================
            // 2. Handle /USER
            // ==========================================
            else if (line.find("USER ") == 0) {

                size_t firstSpace = line.find(' ');
                size_t secondSpace = line.find(' ', firstSpace + 1);

                if (firstSpace != std::string::npos && secondSpace != std::string::npos) {

                    std::string realUser = line.substr(firstSpace + 1, secondSpace - firstSpace - 1);
                    _clients[fd].setUsername(realUser);

                }

                std::string welcome = ":127.0.0.1 001 " + _clients[fd].getNickname() + " :Welcome to the IRCSERV Network! ✨\r\n";
                send(fd, welcome.c_str(), welcome.length(), 0);

            }



            // ==========================================
            // 3. Handle /JOIN (The Ultimate Gatekeeper)
            // ==========================================
            else if (line.find("JOIN ") == 0) {

                std::string channelName;
                std::string providedKey = "";
                size_t firstSpace = line.find(' ');
                size_t secondSpace = line.find(' ', firstSpace + 1);

                // 1. Parse Name and Password safely
                if (secondSpace != std::string::npos) {

                    channelName = line.substr(firstSpace + 1, secondSpace - firstSpace - 1);
                    providedKey = line.substr(secondSpace + 1);
                    
                    // ✨ HEAVY DUTY CLEANER: Strip ALL invisible characters from the password!
                    size_t keyEnd = providedKey.find_last_not_of(" \r\n\t");
                    if (keyEnd != std::string::npos) providedKey = providedKey.substr(0, keyEnd + 1);

                } else {

                    channelName = line.substr(firstSpace + 1);

                }

                // Strip invisible characters from the channel name!
                size_t endpos = channelName.find_last_not_of(" \r\n\t");

                if (endpos != std::string::npos) channelName = channelName.substr(0, endpos + 1);

                bool isNewChannel = false;

                if (_channels.find(channelName) == _channels.end()) {
                    _channels[channelName] = Channel(channelName);
                    isNewChannel = true;
                }

                // ✨ MODULE: THE GATEKEEPERS ✨
                if (!isNewChannel) {
                    
                    // Gatekeeper 1: Invite Only (+i)
                    if (_channels[channelName].isInviteOnly() && !_channels[channelName].isInvited(_clients[fd].getNickname())) {

                        std::string err = ":127.0.0.1 473 " + _clients[fd].getNickname() + " " + channelName + " :Cannot join channel (+i)\r\n";
                        send(fd, err.c_str(), err.length(), 0);
                        continue; // 🛑 BLOCKED

                    }
                    
                    // Gatekeeper 2: Password Required (+k)
                    // Even if invited, they MUST bring the key!
                    if (!_channels[channelName].getPassword().empty() && _channels[channelName].getPassword() != providedKey) {

                        std::string err = ":127.0.0.1 475 " + _clients[fd].getNickname() + " " + channelName + " :Cannot join channel (+k) - Bad Key\r\n";
                        send(fd, err.c_str(), err.length(), 0);
                        continue; // 🛑 BLOCKED

                    }

                    // Gatekeeper 3: User Limit (+l)
                    if (_channels[channelName].getUserLimit() > 0 && _channels[channelName].getClients().size() >= _channels[channelName].getUserLimit()) {

                        std::string err = ":127.0.0.1 471 " + _clients[fd].getNickname() + " " + channelName + " :Cannot join channel (+l) - Channel Full\r\n";
                        send(fd, err.c_str(), err.length(), 0);
                        continue; // 🛑 BLOCKED

                    }

                }
                
                // IF THEY SURVIVE ALL GATEKEEPERS:
                _channels[channelName].addClient(&_clients[fd]);


                // ✨ THE CROWNING (First person Creating The Channel gets the @ Operator's Crown status) ✨
                if (isNewChannel) {
                    _channels[channelName].addOperator(fd);
                }

                std::string prefix = ":" + _clients[fd].getNickname() + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd();
                std::string joinMsg = prefix + " JOIN :" + channelName + "\r\n";
                
                send(fd, joinMsg.c_str(), joinMsg.length(), 0);
                broadcastToChannel(joinMsg, fd, channelName);

                // TOPIC
                std::string currentTopic = _channels[channelName].getTopic();

                if (!currentTopic.empty()) {

                    std::string topicReply = ":127.0.0.1 332 " + _clients[fd].getNickname() + " " + channelName + " :" + currentTopic + "\r\n";
                    send(fd, topicReply.c_str(), topicReply.length(), 0);

                }

                // ✨ NAMES LIST (Now with @ Operator symbols!) ✨
                std::string clientsList = "";
                std::vector<Client*> chanClients = _channels[channelName].getClients();
                for (size_t i = 0; i < chanClients.size(); i++) {

                    if (_channels[channelName].isOperator(chanClients[i]->getFd())) {
                        clientsList += "@"; // Add the VIP badge!
                    }
                    clientsList += chanClients[i]->getNickname() + " ";

                }
                
                std::string nameReply = ":127.0.0.1 353 " + _clients[fd].getNickname() + " = " + channelName + " :" + clientsList + "\r\n";
                send(fd, nameReply.c_str(), nameReply.length(), 0);
                
                std::string endNames = ":127.0.0.1 366 " + _clients[fd].getNickname() + " " + channelName + " :End of /NAMES list\r\n";
                send(fd, endNames.c_str(), endNames.length(), 0);

            }



            // =======================================================================================
            // 4. Handle /PRIVMSG (Public Channels & Private Messages!) | irssi /QUOTE PRIVMSG or /MSG
            // =======================================================================================
            else if (line.find("PRIVMSG ") == 0) {

                size_t firstSpace = line.find(' ');
                size_t secondSpace = line.find(' ', firstSpace + 1);
                
                if (firstSpace != std::string::npos && secondSpace != std::string::npos) {

                    std::string target = line.substr(firstSpace + 1, secondSpace - firstSpace - 1);
                    
                    std::string prefix = ":" + _clients[fd].getNickname() + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd();
                    std::string formattedMsg = prefix + " " + line + "\r\n";
                    
                    std::cout << "[CHAT] " << _clients[fd].getNickname() << " to " << target << " -> " << line << "\n";

                    if (target[0] == '#') {
                        // Send to the room!
                        broadcastToChannel(formattedMsg, fd, target);
                    } else {
                        // Send to the private user!
                        for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {
                            if (it->second.getNickname() == target) {
                                send(it->first, formattedMsg.c_str(), formattedMsg.length(), 0);
                                break;
                            }
                        }
                    }
                }
            }



            // ==========================================
            // 5. Handle /PING (The Heartbeat Fix! 💓)
            // ==========================================
            else if (line.find("PING ") == 0) {

                // Irssi sends: PING <token>
                // We must send: :127.0.0.1 PONG 127.0.0.1 :<token>\r\n
                std::string token = line.substr(5);
                std::string pongMsg = ":127.0.0.1 PONG 127.0.0.1 :" + token + "\r\n";
                
                std::cout << "[HEARTBEAT 💓] PING received, sending PONG back to FD " << fd << "\n";
                send(fd, pongMsg.c_str(), pongMsg.length(), 0);

            }



            // ==========================================
            // 6. Handle /TOPIC
            // ==========================================
            else if (line.find("TOPIC ") == 0) {

                size_t firstSpace = line.find(' ');
                size_t secondSpace = line.find(' ', firstSpace + 1);

                std::string channelName;
                std::string newTopic = "";

                bool settingTopic = false;

                // Determine if we are SETTING a topic or VIEWING a topic
                if (secondSpace != std::string::npos) {

                    channelName = line.substr(firstSpace + 1, secondSpace - firstSpace - 1);
                    newTopic = line.substr(secondSpace + 1);
                    
                    // The topic usually starts with a ':', we need to strip it
                    if (newTopic[0] == ':') {
                        newTopic = newTopic.substr(1);
                    }
                    settingTopic = true;

                } else {

                    channelName = line.substr(firstSpace + 1);

                }

                // Clean up any trailing garbage from Irssi
                size_t endpos = channelName.find_last_not_of(" \r\n\t");

                if (endpos != std::string::npos) {
                    channelName = channelName.substr(0, endpos + 1);
                }

                // Check if channel exists
                if (_channels.find(channelName) != _channels.end()) {

                    if (settingTopic) {

                        // ✨ ENFORCE MODE +t ✨
                        if (_channels[channelName].isTopicRestricted() && !_channels[channelName].isOperator(fd)) {

                            std::string err = ":127.0.0.1 482 " + _clients[fd].getNickname() + " " + channelName + " :You're not channel operator\r\n";
                            send(fd, err.c_str(), err.length(), 0);

                        } else {

                            // 1. Set the new topic in the Channel object
                            _channels[channelName].setTopic(newTopic);
                            
                            // 2. Broadcast the change to everyone in the room!
                            std::string prefix = ":" + _clients[fd].getNickname() + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd();
                            std::string topicMsg = prefix + " TOPIC " + channelName + " :" + newTopic + "\r\n";
                            
                            send(fd, topicMsg.c_str(), topicMsg.length(), 0); 
                            broadcastToChannel(topicMsg, fd, channelName);    
                            
                        }

                    } else {

                        // Just viewing the topic
                        std::string currentTopic = _channels[channelName].getTopic();

                        if (currentTopic.empty()) {
                            // 331 RPL_NOTOPIC
                            std::string reply = ":127.0.0.1 331 " + _clients[fd].getNickname() + " " + channelName + " :No topic is set\r\n";
                            send(fd, reply.c_str(), reply.length(), 0);
                        } else {
                            // 332 RPL_TOPIC
                            std::string reply = ":127.0.0.1 332 " + _clients[fd].getNickname() + " " + channelName + " :" + currentTopic + "\r\n";
                            send(fd, reply.c_str(), reply.length(), 0);
                        }

                    }

                } else {

                    // 403 ERR_NOSUCHCHANNEL
                    std::string reply = ":127.0.0.1 403 " + _clients[fd].getNickname() + " " + channelName + " :No such channel\r\n";
                    send(fd, reply.c_str(), reply.length(), 0);

                }

            }



            // ==========================================
            // 7. Handle /INVITE
            // ==========================================
            else if (line.find("INVITE ") == 0) {

                size_t firstSpace = line.find(' ');
                size_t secondSpace = line.find(' ', firstSpace + 1);

                if (firstSpace == std::string::npos || secondSpace == std::string::npos) {
                    // If NOT enough parameters? - Ignore or send error (461)
                    continue;
                }

                std::string targetNick = line.substr(firstSpace + 1, secondSpace - firstSpace - 1);
                std::string channelName = line.substr(secondSpace + 1);

                // Clean channel name
                size_t endpos = channelName.find_last_not_of(" \r\n\t");
                if (endpos != std::string::npos) channelName = channelName.substr(0, endpos + 1);

                // 1. Does the channel exist?
                if (_channels.find(channelName) == _channels.end()) {
                    std::string err = ":127.0.0.1 403 " + _clients[fd].getNickname() + " " + channelName + " :No such channel\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;
                }

                // 2. Is the Inviter in that channel?
                if (!_channels[channelName].isClientInChannel(fd)) {
                    std::string err = ":127.0.0.1 442 " + _clients[fd].getNickname() + " " + channelName + " :You're not on that channel\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;
                }

                // 3. Does the target user exist on the server?
                int targetFd = -1;

                for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {

                    if (it->second.getNickname() == targetNick) {
                        targetFd = it->first;
                        break;
                    }

                }

                if (targetFd == -1) {
                    std::string err = ":127.0.0.1 401 " + _clients[fd].getNickname() + " " + targetNick + " :No such nick\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;
                }

                // 4. Is the target user ALREADY in the channel?
                if (_channels[channelName].isClientInChannel(targetFd)) {
                    std::string err = ":127.0.0.1 443 " + _clients[fd].getNickname() + " " + targetNick + " " + channelName + " :is already on channel\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;
                }

                // --- EVERYTHING IS VALID BLAH BLAH BLAH! ---

                // 5. Add to the Guest List
                _channels[channelName].addInvite(targetNick);

                // 6. Tell the Inviter success (RPL_INVITING 341)
                std::string rplInviting = ":127.0.0.1 341 " + _clients[fd].getNickname() + " " + targetNick + " " + channelName + "\r\n";
                send(fd, rplInviting.c_str(), rplInviting.length(), 0);

                // 7. Send the INVITE message to the Target
                std::string prefix = ":" + _clients[fd].getNickname() + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd();
                std::string inviteNotify = prefix + " INVITE " + targetNick + " :" + channelName + "\r\n";
                send(targetFd, inviteNotify.c_str(), inviteNotify.length(), 0);

                std::cout << "[INVITE] " << _clients[fd].getNickname() << " invited " << targetNick << " to " << channelName << "\n";
            }



            // ===========================================================
            // 8. Handle /MODE    ( The Ultimate 5-Flags: +i +o +t +k +l )
            // ===========================================================
            else if (line.find("MODE ") == 0) {

                // 1. Split the command into words (tokens) safely
                std::vector<std::string> tokens;
                size_t start = 0, end = 0;

                while ((end = line.find(' ', start)) != std::string::npos) {

                    if (end != start) tokens.push_back(line.substr(start, end - start));
                    start = end + 1;

                }

                if (start < line.length()) tokens.push_back(line.substr(start));

                // Clean the last token
                if (!tokens.empty()) {

                    size_t pos = tokens.back().find_last_not_of("\r\n\t");
                    if (pos != std::string::npos) tokens.back() = tokens.back().substr(0, pos + 1);

                }

                if (tokens.size() < 3) continue; // We need at least: MODE #channel +flag

                std::string channelName = tokens[1];
                std::string modeString = tokens[2];
                std::string modeArg = (tokens.size() > 3) ? tokens[3] : ""; // The password, nick, or limit!

                if (_channels.find(channelName) == _channels.end()) {
                    std::string err = ":127.0.0.1 403 " + _clients[fd].getNickname() + " " + channelName + " :No such channel\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;
                }

                if (!_channels[channelName].isOperator(fd)) {
                    std::string err = ":127.0.0.1 482 " + _clients[fd].getNickname() + " " + channelName + " :You're not channel operator\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;
                }

                // Process the flags!
                if (modeString.length() >= 2) {

                    char sign = modeString[0]; // '+' or '-'
                    char flag = modeString[1]; // 'i', 't', 'k', 'o', 'l'

                    bool modeChanged = false;

                    std::string broadcastArg = "";

                    if (flag == 'i') {
                        _channels[channelName].setInviteOnly(sign == '+');
                        modeChanged = true;
                    }

                    else if (flag == 't') {
                        _channels[channelName].setTopicRestricted(sign == '+');
                        modeChanged = true;
                    }

                    else if (flag == 'k') {

                        if (sign == '+') {

                            if (modeArg.empty()) continue; // Need a password!
                            _channels[channelName].setPassword(modeArg);
                            broadcastArg = " " + modeArg;
                            modeChanged = true;

                        } else if (sign == '-') {

                            _channels[channelName].setPassword("");
                            modeChanged = true;
                            if (!modeArg.empty()) broadcastArg = " " + modeArg; 

                        }

                    }

                    else if (flag == 'l') {

                        if (sign == '+') {
                            if (modeArg.empty()) continue; // Need a number!
                            _channels[channelName].setUserLimit(std::atoi(modeArg.c_str()));
                            broadcastArg = " " + modeArg;
                            modeChanged = true;
                        } else if (sign == '-') {
                            _channels[channelName].setUserLimit(0); // 0 means no limit
                            modeChanged = true;
                        }

                    }

                    else if (flag == 'o') {

                        if (modeArg.empty()) continue; // Need a nickname!
                        
                        // Find the target user by nickname
                        int targetFd = -1;

                        for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {

                            if (it->second.getNickname() == modeArg) {
                                targetFd = it->first;
                                break;
                            }

                        }

                        if (targetFd != -1 && _channels[channelName].isClientInChannel(targetFd)) {

                            if (sign == '+') _channels[channelName].addOperator(targetFd);
                            else if (sign == '-') _channels[channelName].removeOperator(targetFd);

                            broadcastArg = " " + modeArg;
                            modeChanged = true;

                        } else {

                            std::string err = ":127.0.0.1 441 " + _clients[fd].getNickname() + " " + modeArg + " " + channelName + " :They aren't on that channel\r\n";
                            send(fd, err.c_str(), err.length(), 0);

                        }
                    }

                    // If a valid mode was processed, tell everyone!
                    if (modeChanged) {

                        std::string prefix = ":" + _clients[fd].getNickname() + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd();
                        std::string modeMsg = prefix + " MODE " + channelName + " " + sign + flag + broadcastArg + "\r\n";
                        send(fd, modeMsg.c_str(), modeMsg.length(), 0);
                        broadcastToChannel(modeMsg, fd, channelName);
                        std::cout << "[MODE] " << channelName << " " << sign << flag << broadcastArg << "\n";

                    }

                }
            }



            // ==========================================
            // 9. Handle /KICK + Msgs (The Final Boss!)
            // ==========================================
            else if (line.find("KICK ") == 0) {

                size_t firstSpace = line.find(' ');
                size_t secondSpace = line.find(' ', firstSpace + 1);

                if (firstSpace == std::string::npos || secondSpace == std::string::npos) continue;

                std::string channelName = line.substr(firstSpace + 1, secondSpace - firstSpace - 1);
                
                // Parse the target nick and the optional reason
                std::string remainder = line.substr(secondSpace + 1);
                size_t thirdSpace = remainder.find(' ');
                
                std::string targetNick;
                std::string reason = "Kicked by operator"; // Default reason if none provided
                
                if (thirdSpace != std::string::npos) {
                    targetNick = remainder.substr(0, thirdSpace);
                    reason = remainder.substr(thirdSpace + 1);
                    if (!reason.empty() && reason[0] == ':') {
                        reason = reason.substr(1); // Strip the colon Irssi puts on reasons
                    }
                } else {
                    targetNick = remainder;
                }

                // ✨ Cleaning up invisible characters: Carriage, New Line, Tab ✨
                size_t endpos = targetNick.find_last_not_of(" \r\n\t");
                if (endpos != std::string::npos) targetNick = targetNick.substr(0, endpos + 1);
                
                endpos = reason.find_last_not_of(" \r\n\t");
                if (endpos != std::string::npos) reason = reason.substr(0, endpos + 1);
                
                // --- MODULE: THE GATEKEEPERS ---
                
                // 1. Channel exists?
                if (_channels.find(channelName) == _channels.end()) {

                    std::string err = ":127.0.0.1 403 " + _clients[fd].getNickname() + " " + channelName + " :No such channel\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;

                }

                // 2. Is kicker in channel?
                if (!_channels[channelName].isClientInChannel(fd)) {

                    std::string err = ":127.0.0.1 442 " + _clients[fd].getNickname() + " " + channelName + " :You're not on that channel\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;

                }

                // 3. Is kicker an Operator?
                if (!_channels[channelName].isOperator(fd)) {

                    std::string err = ":127.0.0.1 482 " + _clients[fd].getNickname() + " " + channelName + " :You're not channel operator\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;

                }

                // 4. Find target user FD and verify they are in the channel
                int targetFd = -1;
                for (std::map<int, Client>::iterator it = _clients.begin(); it != _clients.end(); ++it) {

                    if (it->second.getNickname() == targetNick) {
                        targetFd = it->first;
                        break;
                    }

                }

                if (targetFd == -1 || !_channels[channelName].isClientInChannel(targetFd)) {

                    std::string err = ":127.0.0.1 441 " + _clients[fd].getNickname() + " " + targetNick + " " + channelName + " :They aren't on that channel\r\n";
                    send(fd, err.c_str(), err.length(), 0);
                    continue;

                }

                // --- THE COWBOY's BOOT EXECUTOR to KICK OUT ---
                
                std::string prefix = ":" + _clients[fd].getNickname() + "!" + _clients[fd].getUsername() + "@" + _clients[fd].getIpAdd();
                std::string kickMsg = prefix + " KICK " + channelName + " " + targetNick + " :" + reason + "\r\n";
                
                // 1. Broadcast the kick to the room FIRST (so the kicked person sees it)
                broadcastToChannel(kickMsg, fd, channelName);
                send(fd, kickMsg.c_str(), kickMsg.length(), 0); // Send it back to the kicker too
                
                // 2. Actually remove them from the C++ vectors
                _channels[channelName].removeClient(targetFd);
                _channels[channelName].removeOperator(targetFd); // Strip them of VIP status if they had it
                
                std::cout << "[KICK] " << targetNick << " was kicked from " << channelName << " by " << _clients[fd].getNickname() << " (" << reason << ")\n";
            }


        }
        
        _clients[fd].setBuffer(msg);
    }
}
