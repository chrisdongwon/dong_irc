/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:24:39 by cwon              #+#    #+#             */
/*   Updated: 2026/12/27 13:46:13 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MESSAGE_HPP_
#define MESSAGE_HPP_

#include <string>
#include <vector>

class Client;
class Server;

typedef void (*CommandFn)(Server&, Client&, const struct Message&);

struct Message {
  static Message parse(const std::string& line);
  std::string prefix;
  std::string command;  // uppercased by parse()
  std::vector<std::string> params;
};

void dispatch(Server&, Client&, const Message&);  // 421 unknown, 451 not registered, else call handler
void cmdPass(Server&, Client&, const Message&);   // ...one per command, defined in commands/*.cpp

#endif  // MESSAGE_HPP_
