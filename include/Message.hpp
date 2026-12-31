/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Message.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:24:39 by cwon              #+#    #+#             */
/*   Updated: 2026/12/31 13:09:20 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MESSAGE_HPP_
#define MESSAGE_HPP_

#include <string>
#include <vector>

struct Message {
  std::string command;
  std::vector<std::string> params;
};

Message parse(const std::string& line);

#endif  // MESSAGE_HPP_
