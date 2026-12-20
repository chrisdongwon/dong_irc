/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Server.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 16:46:29 by cwon              #+#    #+#             */
/*   Updated: 2026/12/20 17:20:28 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SERVER_HPP_
#define SERVER_HPP_

#include <poll.h>

#include <map>
#include <string>
#include <vector>

class Channel;
class Client;

class Server {
 public:
  Server(int port, const std::string& password);
  ~Server();  // deletes every Client and Channel, closes the listen fd

  Client* findClient(const std::string& nick);  // linear scan, case-insensitive
  Channel* findChannel(const std::string& name);
  Channel* createChannel(const std::string& name);

  // for the command handlers:
  const std::string& password() const;
  const std::string& name() const;  // server name used in prefixes

  void dropIfEmpty(Channel*);
  void run();

 private:
  void acceptClient();
  void handleLine(Client&, const std::string& line);  // Message::parse + dispatch  <- the seam
  void readFrom(Client&);
  void reap();  // dead clients: QUIT to channel peers, leave channels, delete
  void setupSocket();
  void writeTo(Client&);

  int listenFd_, port_;
  std::map<int, Client*> clients_;            // owns the Clients
  std::map<std::string, Channel*> channels_;  // owns the Channels, key = lowercased name
  std::string password_;
  std::vector<pollfd> pollfds_;  // rebuilt at the top of every iteration
};

#endif  // SERVER_HPP_
