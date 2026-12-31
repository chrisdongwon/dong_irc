/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Commands.cpp                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 14:29:20 by cwon              #+#    #+#             */
/*   Updated: 2026/12/31 15:26:21 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include <cctype>

#include "Message.hpp"
#include "Server.hpp"

static bool isValidNick(const std::string& nick) {
  const std::string special = "[]\\`_^{|}";

  if (nick.empty() || nick.size() > 30)
    return false;
  for (std::size_t i = 0; i < nick.size(); ++i) {
    const unsigned char c = nick[i];
    if (std::isalpha(c) || special.find(c) != std::string::npos)
      continue;
    if (i > 0 && (std::isdigit(c) || c == '-'))
      continue;
    return false;
  }
  return true;
}

static std::string toLower(std::string str) {
  for (std::size_t i = 0; i < str.size(); ++i)
    str[i] = std::tolower(static_cast<unsigned char>(str[i]));
  return str;
}

static void reply(Client& client, const std::string& code,
                  const std::string& text) {
  const std::string target = client.nick().empty() ? "*" : client.nick();
  client.queue(":ircserv " + code + " " + target + " " + text);
}

static void welcome(Client& client) {
  reply(client, "001",
        ":Welcome to the IRC network, " + client.nick() + "!" + client.user() +
            "@localhost");
  reply(client, "002", ":Your host is ircserv");
  reply(client, "003", ":This server was created for ft_irc");
  reply(client, "004", "ircserv 1.0 o itkol");
}

bool Server::nickInUse(const std::string& nick, const Client& self) const {
  const std::string target = toLower(nick);

  for (std::map<int, Client>::const_iterator it = clients_.begin();
       it != clients_.end(); ++it)
    if (it->first != self.fd() && toLower(it->second.nick()) == target)
      return true;
  return false;
}

void Server::handleLine(int fd, const std::string& line) {
  const Message msg = parse(line);
  if (msg.command.empty())
    return;

  Client& client = clients_.find(fd)->second;
  const bool wasRegistered = client.isRegistered();

  if (msg.command == "CAP")
    return;
  else if (msg.command == "PASS")
    handlePass(client, msg);
  else if (msg.command == "NICK")
    handleNick(client, msg);
  else if (msg.command == "USER")
    handleUser(client, msg);
  else if (msg.command == "PING")
    client.queue(":ircserv PONG ircserv :" +
                 (msg.params.empty() ? "" : msg.params[0]));
  else if (!client.isRegistered())
    reply(client, "451", ":You have not registered");
  else
    reply(client, "421", msg.command + " :Unknown command");

  if (!wasRegistered && client.isRegistered())
    welcome(client);
  else if (!client.passed() && !client.nick().empty() &&
           !client.user().empty() &&
           (msg.command == "NICK" || msg.command == "USER"))
    reply(client, "464", ":Password incorrect");
}

void Server::handleNick(Client& client, const Message& msg) {
  if (msg.params.empty() || msg.params[0].empty()) {
    reply(client, "431", ":No nickname given");
    return;
  }

  const std::string& nick = msg.params[0];
  if (!isValidNick(nick))
    reply(client, "432", nick + " :Erroneous nickname");
  else if (nickInUse(nick, client))
    reply(client, "433", nick + " :Nickname is already in use");
  else {
    if (client.isRegistered())
      client.queue(":" + client.nick() + "!" + client.user() +
                   "@localhost NICK :" + nick);
    client.set_nick(nick);
  }
}

void Server::handlePass(Client& client, const Message& msg) {
  if (client.isRegistered())
    reply(client, "462", ":You may not reregister");
  else if (msg.params.empty())
    reply(client, "461", "PASS :Not enough parameters");
  else if (msg.params[0] != password_) {
    client.set_passed(false);
    reply(client, "464", ":Password incorrect");
  } else
    client.set_passed(true);
}

void Server::handleUser(Client& client, const Message& msg) {
  if (client.isRegistered())
    reply(client, "462", ":You may not reregister");
  else if (msg.params.size() < 4 || msg.params[0].empty())
    reply(client, "461", "USER :Not enough parameters");
  else
    client.set_user(msg.params[0]);
}
