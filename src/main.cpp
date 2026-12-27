/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:37:53 by cwon              #+#    #+#             */
/*   Updated: 2026/12/27 16:39:01 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <iostream>
#include <string>

#include "Server.hpp"

static bool isValidPort(const std::string& str, int& port) {
  long value = 0;
  
  for (std::size_t i = 0; i < str.size(); ++i) {
    if (str[i] < '0' || str[i] > '9')
      return false;
    value = value * 10 + (str[i] - '0');
    if (value > 65535)
      return false;
  }
  if (value == 0)
    return false;

  port = static_cast<int>(value);
  return true;
}

int main(int argc, char** argv) {
  if (argc != 3) {
    std::cerr << "usage: ./ircserv <port> <password>" << std::endl;
    return 1;
  }

  int port = 0;
  if (!isValidPort(argv[1], port)) {
    std::cerr << "Error: port must be an integer from 1 to 65535" << std::endl;
    return 1;
  }

  const std::string pass(argv[2]);
  if (pass.empty()) {
    std::cerr << "Error: password must not be empty" << std::endl;
    return 1;
  }

  try {
    Server server(port, pass);
    server.run();
  } catch (const std::exception& e) {
    std::cerr << "Error: " << e.what() << std::endl;
    return 1;
  }

  return 0;
}
