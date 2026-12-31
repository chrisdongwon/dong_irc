/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:18:22 by cwon              #+#    #+#             */
/*   Updated: 2026/12/31 15:28:33 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

static void truncate(std::string& str) {
  if (str.size() > 510)
    str.resize(510);
}

Client::Client(int fd) : passed_(false), fd_(fd) {}

bool Client::passed() const {
  return passed_;
}

int Client::fd() const {
  return fd_;
}

const std::string& Client::nick() const {
  return nick_;
}

const std::string& Client::output() const {
  return output_;
}

const std::string& Client::user() const {
  return user_;
}

void Client::set_nick(const std::string& nick) {
  nick_ = nick;
}

void Client::set_passed(bool passed) {
  passed_ = passed;
}

void Client::set_user(const std::string& user) {
  user_ = user;
}

bool Client::extractLine(std::string& line) {
  const std::string::size_type end = input_.find('\n');
  if (end == std::string::npos) {
    truncate(input_);
    return false;
  }

  line = input_.substr(0, end);
  input_.erase(0, end + 1);

  if (!line.empty() && line[line.size() - 1] == '\r')
    line.erase(line.size() - 1);

  truncate(line);
  return true;
}

bool Client::isRegistered() const {
  return passed_ && !nick_.empty() && !user_.empty();
}

void Client::appendInput(const char* buffer, std::size_t n) {
  input_.append(buffer, n);
}

void Client::consumeOutput(std::size_t n) {
  output_.erase(0, n);
}

void Client::queue(const std::string& msg) {
  output_ += msg.substr(0, 510) + "\r\n";
}
