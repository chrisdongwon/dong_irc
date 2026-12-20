/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Replies.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:28:03 by cwon              #+#    #+#             */
/*   Updated: 2026/12/20 17:28:45 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef REPLIES_HPP_
#define REPLIES_HPP_

#include <string>

std::string numeric(const std::string& server, int code,
                    const std::string& nick, const std::string& rest);
// -> ":ircserv 001 nick :Welcome..."   (code zero-padded to 3 digits)

#endif  //REPLIES_HPP_
