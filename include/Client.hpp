/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:02:30 by cwon              #+#    #+#             */
/*   Updated: 2026/12/31 15:20:36 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP_
#define CLIENT_HPP_

#include <string>

class Client {
 public:
  explicit Client(int fd = -1);

  bool passed() const;
  int fd() const;
  const std::string& nick() const;
  const std::string& output() const;
  const std::string& user() const;

  void set_nick(const std::string &nick);
  void set_passed(bool passed);
  void set_user(const std::string &user);
  
  bool extractLine(std::string& line);
  bool isRegistered() const;
  
  void appendInput(const char* buffer, std::size_t n);
  void consumeOutput(std::size_t n);
  void queue(const std::string& msg);

 private:
  bool passed_;
  int fd_;
  std::string input_;
  std::string nick_;
  std::string output_;
  std::string user_;
};

#endif  // CLIENT_HPP_
