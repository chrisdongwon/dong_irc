/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Client.hpp                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:02:30 by cwon              #+#    #+#             */
/*   Updated: 2026/12/27 18:55:33 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CLIENT_HPP_
#define CLIENT_HPP_

#include <string>

class Client {
 public:
  explicit Client(int fd = -1);

  bool extractLine(std::string &line);
  const std::string& output() const;
  void appendInput(const char* buffer, std::size_t n);
  void consumeOutput(std::size_t n);

 private:
  void truncate(std::string& str);

  int fd_;
  std::string input_;
  std::string output_;
};

#endif  // CLIENT_HPP_
