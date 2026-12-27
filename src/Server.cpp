/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:18:19 by cwon              #+#    #+#             */
/*   Updated: 2026/12/27 18:58:33 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Server.hpp"

#include <netinet/in.h>
#include <sys/fcntl.h>
#include <sys/poll.h>
#include <sys/socket.h>
#include <unistd.h>

#include <cerrno>
#include <csignal>
#include <cstring>
#include <iostream>
#include <stdexcept>
#include <string>

Server::Server(int port, const std::string& password)
    : port_(port), password_(password), fd_(-1) {}

void Server::run() {
  std::signal(SIGPIPE, SIG_IGN);

  setupSocket();
  addFd(fd_);

  std::cout << "Listening on port " << port_ << std::endl;

  while (true) {
    for (std::size_t i = 1; i < pollfds_.size(); ++i) {
      pollfds_[i].events = POLLIN;
      if (!clients_.find(pollfds_[i].fd)->second.output().empty())
        pollfds_[i].events |= POLLOUT;
    }

    if (poll(&pollfds_[0], pollfds_.size(), -1) == -1)
      throw error("poll");

    for (std::size_t i = 1; i < pollfds_.size();) {
      const int fd = pollfds_[i].fd;
      const short revents = pollfds_[i].revents;
      bool alive = !(revents & POLLNVAL);

      if (alive && (revents & (POLLIN | POLLHUP | POLLERR)))
        alive = read(fd);
      if (alive && (revents & POLLOUT))
        alive = write(fd);
      if (!alive)
        remove(i);
      else
        ++i;
    }

    if (pollfds_[0].revents & POLLIN)
      acceptClient();
  }
}

bool Server::read(int fd) {
  char buffer[512];
  const ssize_t n = recv(fd, buffer, sizeof(buffer), 0);

  if (n <= 0)
    return false;

  Client& client = clients_.find(fd)->second;
  client.appendInput(buffer, n);

  std::string line;
  while (client.extractLine(line)) {
    if (!line.empty())
      handleLine(fd, line);
  }
  return true;
}

bool Server::write(int fd) {
  Client& client = clients_.find(fd)->second;
  if (client.output().empty())
    return true;

  ssize_t n = send(fd, client.output().c_str(), client.output().size(), 0);
  if (n == -1)
    return false;
  client.consumeOutput(n);
  return true;
}

std::runtime_error Server::error(const std::string& call) {
  return std::runtime_error(call + ": " + std::strerror(errno));
}

void Server::acceptClient() {
  const int fd = accept(fd_, NULL, NULL);
  if (fd == -1)
    return;
  if (fcntl(fd, F_SETFL, O_NONBLOCK) == -1) {
    close(fd);
    return;
  }
  clients_.insert(std::make_pair(fd, Client(fd)));
  addFd(fd);
  std::cout << "fd " << fd << " connected" << std::endl;
}

void Server::addFd(int fd) {
  pollfds_.push_back((pollfd){fd, POLLIN, 0});
}

void Server::remove(std::size_t index) {
  const int fd = pollfds_[index].fd;
  close(fd);
  clients_.erase(fd);
  pollfds_.erase(pollfds_.begin() + index);
  std::cout << "fd " << fd << " disconnected" << std::endl;
}

void Server::setupSocket() {
  fd_ = socket(AF_INET, SOCK_STREAM, 0);
  if (fd_ == -1)
    throw error("socket");

  int opt = 1;
  if (setsockopt(fd_, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt)) == -1)
    throw error("setsockopt");

  if (fcntl(fd_, F_SETFL, O_NONBLOCK) == -1)
    throw error("fcntl");

  sockaddr_in addr = {};
  addr.sin_family = AF_INET;
  addr.sin_port = htons(port_);
  addr.sin_addr.s_addr = htonl(INADDR_ANY);

  if (bind(fd_, reinterpret_cast<sockaddr*>(&addr), sizeof(addr)) == -1)
    throw error("bind");

  if (listen(fd_, SOMAXCONN) == -1)
    throw error("listen");
}

// To reply: _clients.find(fd)->second.queue("...");
void Server::handleLine(int fd, const std::string& line) {
  std::cout << "fd " << fd << ": " << line << std::endl;
  std::cout << "[ready for command parsing]" << std::endl;
}
