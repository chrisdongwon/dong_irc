/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:46:29 by cwon              #+#    #+#             */
/*   Updated: 2026/12/27 18:54:17 by cwon             ###   ########.fr       */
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

class Server {
 public:
  Server(int port, const std::string& password);

  void run();

 private:
  bool read(int fd);
  bool write(int fd);
  std::runtime_error error(const std::string& call);

  void acceptClient();
  void addFd(int fd);
  void remove(std::size_t index);
  void setupSocket();

  void handleLine(int fd, const std::string& line);

  const int port_;
  const std::string password_;
  int fd_;
  std::vector<pollfd> pollfds_;
  std::map<int, Client> clients_;
};

#endif  // SERVER_HPP_
