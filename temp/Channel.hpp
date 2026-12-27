/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cwon <cwon@student.42bangkok.com>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/20 17:11:02 by cwon              #+#    #+#             */
/*   Updated: 2026/12/20 17:21:08 by cwon             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP_
#define CHANNEL_HPP_

#include <set>
#include <string>

class Client;

class Channel {  // membership, ops, invites, modes
 public:
  explicit Channel(const std::string& name);

  bool has(Client*) const;
  bool isOp(Client*) const;
  bool isInvited(Client*) const;

  void add(Client*);
  void addOp(Client*);
  void broadcast(const std::string& msg, Client* except = NULL);
  void invite(Client*);
  void remove(Client*);  // remove also clears op + invite
  void removeOp(Client*);

  size_t size() const;

  std::string namesList() const;  // "@op user user"
                                  // topic, key, limit, inviteOnly, topicLocked: getters+setters
 private:
  bool inviteOnly_, topicLocked_;
  size_t limit_;  // 0 = no limit
  std::string key_, name_, topic_;
  std::set<Client*> invited_, members_, ops_;
};

#endif  // CHANNEL_HPP_
