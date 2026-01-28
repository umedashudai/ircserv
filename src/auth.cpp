/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   auth.cpp                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: shuu <shuu@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/24 16:01:11 by shuu              #+#    #+#             */
/*   Updated: 2026/01/28 14:41:47 by shuu             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../inc/Server.hpp"

//このファイルはIRCserverにclientを登録する機能を提供している
//client登録には初めにPASSでパスワードを登録してNICK・USERコマンドでニックネーム、ユーザー情報を登録する
//パスワードを登録できなければ、NICK・USERでユーザー情報を登録することはできない

void Server::client_auth(int fd, std::string cmd) {
    Client* cli = this->GetClient(fd);
    cmd = cmd.substr(4);
    std::cout << "in client_auth" << cmd << std::endl;
    size_t found = cmd.find_first_not_of(" \v\t");
    if (found < cmd.size()) {
        cmd = cmd.substr(found);
        if (cmd[0] == ':')
            cmd.erase(cmd.begin());
    }
    if (cmd.empty() || found == std::string::npos) {
        _sendResponse(ERR_NEEDMOREPARAMS(std::string("*")), fd);
        return ;
    }
    else if (!cli->getRegistered()) {
       while (!cmd.empty() && (cmd.back() == '\r' || cmd.back() == '\n'))
        cmd.pop_back();
        if (cmd == this->Password)
            cli->setRegistered(true);
        else
            _sendResponse(ERR_PASSWDMISMATCH(std::string("*")), fd);
    }
    else
        _sendResponse(ERR_ALREADYREGISTRED(this->GetClient(fd)->GetNick()), fd);
}

bool Server::nickNameInUse(std::string& nickname) {
    for (size_t i = 0; i < this->clients.size(); i++) {
        if (this->clients[i].GetNick() == nickname)
            return true;
    }
    return false;
}

bool Server::is_special(char c) {
    return c == '-' || c == '[' || c == ']' ||
           c == '\\' || c == '`' || c == '^' ||
           c == '{' || c == '}';
}

bool Server::is_vaildNick(std::string& nickname) {
    if (!std::isalpha(nickname[0]))
        return false;
    for (size_t i = 1; i < nickname.size(); i++) {
        if (!(std::isdigit(nickname[i])
        || std::isalpha(nickname[i])
        || is_special(static_cast<unsigned char>(nickname[i]))))
            return false;
    }
    return true;
}

void Server::set_nick(int fd, std::string cmd) {
    Client* cli = this->GetClient(fd);
    cmd = cmd.substr(4);
    size_t found = cmd.find_first_not_of(" \v\t");
    if (found < cmd.size()) {
        cmd = cmd.substr(4);
        if (cmd[0] == ':')
            cmd.erase(cmd.begin());
    }
    if (cmd.empty() || found == std::string::npos) {
        _sendResponse(ERR_NEEDMOREPARAMS(std::string("*")), fd);
        return ;
    }
    if (this->nickNameInUse(cmd) && cli->GetNick() != cmd) {
        std::string inuse = "*";
        if (cli->GetNick().empty())
            cli->SetNick(inuse);
        _sendResponse(ERR_NICKNAMEINUSE(cmd), fd);
        return ;
    }
    if (!is_vaildNick(cmd)) {
        _sendResponse(ERR_ERRONEUSNICKNAME(cmd), fd);
        return ;
    }
    else {
        std::string oldnick = cli->GetNick();
        if (cli && cli->getRegistered()) {
            cli->SetNick(cmd);
            //後でここにチャンネルのoldnameを更新する処理を書く
            if (oldnick == "*" && !cli->GetUser().empty()) {
                cli->setLogedIn(true);
                _sendResponse(RPL_CONNECTED(cli->GetNick()), fd);
            }
            else
                _sendResponse(RPL_NICKCHANGE(oldnick, cli->GetNick()), fd);
            return ;
        }
        else if (cli && !cli->getRegistered())
            _sendResponse(RPL_NICKCHANGE(oldnick, cli->GetNick()), fd);
    }
    if(cli && cli->getRegistered() && !cli->GetUser().empty() && !cli->GetNick().empty() && cli->GetNick() != "*" && !cli->getLogedIn())
	{
		cli->setLogedIn(true);
		_sendResponse(RPL_CONNECTED(cli->GetNick()), fd);
	}
    
}

// RFC1459的にはPARAMETER:<username> <hostname> <servername> <realname>の中で<username>と<realname>をserverは扱うことになっているが
// 一時的に<username>だけを扱うことにする
void Server::set_user(int fd, std::string cmd) {
    Client* cli = this->GetClient(fd);
    std::vector<std::string> split_cmd = cmd_split(cmd);

    if (cli && split_cmd.size() < 5) {
        _sendResponse(ERR_NEEDMOREPARAMS(cli->GetNick()), fd);
        return ;
    }
    else if (cli && !cli->getRegistered()) {
        _sendResponse(ERR_NOTREGISTERED(std::string("*")), fd);
        return ;
    }
    else if ((cli && !cli->GetUser().empty())) {
        _sendResponse(ERR_ALREADYREGISTRED(cli->GetNick()), fd);
        return ;
    }
    else
        cli->SetUser(split_cmd[1]);
    if(cli && cli->getRegistered() && !cli->GetUser().empty() && !cli->GetNick().empty() && cli->GetNick() != "*"  && !cli->getLogedIn())
	{
		cli->setLogedIn(true);
		_sendResponse(RPL_CONNECTED(cli->GetNick()), fd);
	}
}
