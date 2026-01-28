/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   Channel.hpp                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 21:41:32 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 14:56:32 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CHANNEL_HPP
# define CHANNEL_HPP

#include <iostream>
#include <string>
#include <vector>
#include <sys/socket.h>
#include <sys/types.h>
#include <netinet/in.h> 
#include <fcntl.h> 
#include <unistd.h>
#include <arpa/inet.h> 
#include <poll.h>
#include <csignal>
#include "Client.hpp"


class Channel {
    private:
        int invit_only;
	    int topic;
	    int key;
	    int limit;
	    bool topic_restriction;
	    std::string name;
	    std::string time_creation;
	    std::string password;
	    std::string created_at;
	    std::string topic_name;
	    std::vector<Client> clients;
	    std::vector<Client> admins;
	    std::vector<std::pair<char, bool> > modes;
    public:
        void SetInvitOnly(int invit_only);
        void SetTopic(int topic);
        void SetKey(int key);
        void SetLimit(int limit);
        void SetTopicName(std::string topic_name);
        void SetPassword(std::string password);
        void SetName(std::string name);
        void SetTime(std::string time);
        void set_topicRestriction(bool value);
        void setModeAtindex(size_t index, bool mode);
        void set_createiontime();
        int GetInviteOnly();
        int GetTopic();
        int GetKey();
        int GetLimit();
        int GetClientsNumber();
        bool Gettopic_restriction() const;
        bool getModeAtindex(size_t index);
        bool clientInChannel(std::string &nick);
        std::string GetTopicName();
        std::string GetPassword();
        std::string GetName();
        std::string GetTime();
        std::string get_creationtime();
        std::string getModes();
        std::string clientChannel_list();
        Client *get_client(int fd);
        Client *get_admin(int fd);
        Client *GetClientInChannel(std::string name);
        void add_client(Client newClient);
        void add_admin(Client newClient);
        void remove_client(int fd);
        void remove_admin(int fd);
        bool change_clientToAdmin(std::string& nick);
        bool change_adminToClient(std::string& nick);
        void sendTo_all(std::string rpl1);
        void sendTo_all(std::string rpl1, int fd);
};

#endif