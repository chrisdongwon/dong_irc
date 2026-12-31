/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:46:29 by cwon              #+#    #+#             */
/*   Updated: 2026/12/31 15:29:50 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP_
#define SERVER_HPP_

#include <sys/poll.h>

#include <map>
#include <stdexcept>
#include <string>
#include <vector>

#include "Client.hpp"

struct Message;

class Server {
 public:
  Server(int port, const std::string& password);
  ~Server();

  void run();

 private:
  bool read(int fd);
  bool write(int fd);
  std::runtime_error error(const std::string& call);

  void acceptClient();
  void addFd(int fd);
  void removeClient(std::size_t index);
  void setupSocket();

  bool nickInUse(const std::string& nick, const Client& self) const;
  void handleLine(int fd, const std::string& line);
  void handleNick(Client& client, const Message& msg);
  void handlePass(Client& client, const Message& msg);
  void handleUser(Client& client, const Message& msg);

  const int port_;
  const std::string password_;
  int fd_;
  std::vector<pollfd> pollfds_;
  std::map<int, Client> clients_;
};

#endif  // SERVER_HPP_
