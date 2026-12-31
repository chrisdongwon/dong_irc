/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.cpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:29:37 by cwon              #+#    #+#             */
/*   Updated: 2026/12/31 15:23:47 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "Message.hpp"

#include <cctype>

static std::string nextWord(const std::string& line, std::size_t& pos) {
  const std::size_t start = pos;
  while (pos < line.size() && line[pos] != ' ')
    ++pos;
  return line.substr(start, pos - start);
}

static void skipSpaces(const std::string& line, std::string::size_type& pos) {
  while (pos < line.size() && line[pos] == ' ')
    ++pos;
}

static void toUpper(Message& msg) {
  for (std::string::size_type i = 0; i < msg.command.size(); ++i)
    msg.command[i] = std::toupper(static_cast<unsigned char>(msg.command[i]));
}

Message parse(const std::string& line) {
  Message msg;
  std::size_t pos = 0;

  skipSpaces(line, pos);
  if (pos < line.size() && line[pos] == ':') {
    nextWord(line, pos);
    skipSpaces(line, pos);
  }

  msg.command = nextWord(line, pos);
  toUpper(msg);

  skipSpaces(line, pos);
  while (pos < line.size()) {
    if (line[pos] == ':') {
      msg.params.push_back(line.substr(pos + 1));
      break;
    }
    msg.params.push_back(nextWord(line, pos));
    skipSpaces(line, pos);
  }
  return msg;
}
