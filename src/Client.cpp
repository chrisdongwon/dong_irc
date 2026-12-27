/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.cpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:18:22 by cwon              #+#    #+#             */
/*   Updated: 2026/12/27 18:56:01 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Client.hpp"

Client::Client(int fd) : fd_(fd) {}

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

const std::string& Client::output() const {
  return output_;
}

void Client::appendInput(const char* buffer, std::size_t n) {
  input_.append(buffer, n);
}

void Client::consumeOutput(std::size_t n) {
  output_.erase(0, n);
}

void Client::truncate(std::string& str) {
  if (str.size() > 510)
    str.resize(510);
}
