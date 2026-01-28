/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   KICK.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/27 16:43:52 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 15:07:32 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Server.hpp"

void Findk(std::string cmd, std::string tofind, std::string &str) {
    size_t i = 0;

    for (; i < cmd.size(); i++) {
        if (cmd[i] != ' ') {
            std::string tmp;
            for (; i < cmd.size() && cmd[i] != ' '; i++)
                tmp += cmd[i];
            if (tmp == tofind)
                break;
        }
    }
    if (i < cmd.size())
        str = cmd.substr(i);
    i = 0;
    for (; i < str.size() && str[i] == ' '; i++)
        str = str.substr(i);

}

std::string SplitCmdK(std::string &cmd, std::vector<std::string> &tmp) {
    std::stringstream ss(cmd);
    std::string str, reason;
    int count = 3;
    
    while (ss >> str && count--)
        tmp.push_back(str);
    if (tmp.size() != 3)
        return std::string("");
    Findk(cmd, tmp[2], reason);
    return reason;
}

std::string Server::SplitCmdKick(std::string cmd, std::vector<std::string> &tmp, std::string &user, int fd) {
    std::string reason = SplitCmdK(cmd, tmp);

    if (tmp.size() < 3)
        return std::string("");
    tmp.erase(tmp.begin());
    std::string str = tmp[0]; std::string str1;
    user = tmp[1];
    tmp.clear();
    for (size_t i = 0; i < str.size(); i++) {
        if (str[i] == ',') {
            tmp.push_back(str1);
            str1.clear();
        }
        else
            str1 += str[i];
    }
    tmp.push_back(str1);
    for (size_t i = 0; i < tmp.size(); i++) {
        if (*(tmp[i].begin()) == '#')
            tmp[i].erase(tmp[i].begin());
        else {
            senderror(403, GetClient(fd)->GetNick(), tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
            tmp.erase(tmp.begin() + i--);
        }
    }
    return reason;
}


void Server::KICK(int fd, std::string cmd) {
    std::vector<std::string> tmp;
    std::string reason, user;
    reason = this->SplitCmdKick(cmd, tmp, user, fd);
    if (user.empty()) {
        senderror(461, GetClient(fd)->GetNick(), GetClient(fd)->GetFd()," :Not enough parameters\r\n");
        return ;
    }
    for (size_t i = 0; i < tmp.size(); i++) {
        if (this->GetChannel(tmp[i])) {
            Channel *ch = this->GetChannel(tmp[i]);
            if (!ch->get_client(fd) && !ch->get_admin(fd)) {
                senderror(442, this->GetClient(fd)->GetNick(), "#" + tmp[i], this->GetClient(fd)->GetFd(), " :You're not on that channel\r\n");
                continue;
            }
            if (ch->get_admin(fd)) {
                if (ch->GetClientInChannel(user)) {
                    std::stringstream ss;
                    ss << ":" << this->GetClient(fd)->GetNick() << "!~" << GetClient(fd)->GetUser() << "@" << "localhost" << " KICK #" << tmp[i] << " " << user;
                    if (!reason.empty())
                        ss << " :" << reason << "\r\n";
                    else
                        ss << "\r\n";
                    ch->sendTo_all(ss.str());
                    if (ch->get_admin(ch->GetClientInChannel(user)->GetFd()))
                        ch->remove_admin(ch->GetClientInChannel(user)->GetFd());
                    else
                        ch->remove_client(ch->GetClientInChannel(user)->GetFd());
                    if (ch->GetClientsNumber() == 0)
						channels.erase(channels.begin() + i);
                }
                else {
                    senderror(441, GetClient(fd)->GetNick(), "#" + tmp[i], GetClient(fd)->GetFd(), " :They aren't on that channel\r\n");
                    continue;
                }
            } else {
                senderror(482, GetClient(fd)->GetNick(), "#" + tmp[i], GetClient(fd)->GetFd(), " :You're not channel operator\r\n");
                continue;
            }
        } else
			senderror(403, GetClient(fd)->GetNick(), "#" + tmp[i], GetClient(fd)->GetFd(), " :No such channel\r\n");
    }
}