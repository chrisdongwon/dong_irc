/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:02:30 by cwon              #+#    #+#             */
/*   Updated: 2026/12/20 17:05:54 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP_
#define CLIENT_HPP_

#include <string>

class Client {  // one connection + its identity
 public:
  explicit Client(int fd);
  ~Client();  // the only place that close()s the fd

  bool nextLine(std::string& out);  // pops one complete line (no \r\n); false if none
  bool shouldDisconnect() const;

  const std::string& pendingOutput() const;

  int fd() const;

  void appendInput(const char* data, size_t n);
  void consumeOutput(size_t n);  // after a successful send()
  // nick/user/realname/host getters+setters, passOk(), registered(),
  // prefix() -> "nick!user@host"
  void markForDisconnect(const std::string& reason);
  void queue(const std::string& msg);  // appends msg + "\r\n" to the output buffer

 private:
  bool _passOk, _registered, _dead;
  int _fd;
  std::string _nick, _user, _realname, _host, _in, _out, _quitReason;
};

#endif  // CLIENT_HPP_
