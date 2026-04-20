#include "Channel.hpp"
#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

Channel::Channel(std::string name)
{
    this->_name = name;
    this->_topic = "undefined";
    this->_password = "";
    this->_count = 0;
    this->_limit = -1;
    this->_inviteOnly = false;
    this->_setTopic = true;
    this->_setLimit = false;
}

void Channel::set_password(std::string password)
{
    this->_password = password;
}

void Channel::set_topic(std::string topic)
{
    this->_topic = topic;
}

void Channel::add_mumber(Client &client)
{
    int check = 0;
    std::size_t i = 0;
    while (i < _client.size())
    {
        if (client.getNickname() == _client[i]->getNickname())
        {
            check = 1;
            break;
        }

        i++;
    }
    if (check == 0)
    {
        size_t count = 0;

        this->_client.push_back(&client);
        this->_count++;
        std::string logsCln;

        std::string clnNm = "";

        while (count < _client.size())
        {
            bool isAdmin = false;
            size_t a = 0;

            while (a < _admin.size())
            {
                if (_client[count]->getNickname() == _admin[a]->getNickname())
                {
                    isAdmin = true;
                    break;
                }
                a++;
            }
            if (isAdmin)
                clnNm += "@" + _client[count]->getNickname() + " ";
            else
                clnNm += _client[count]->getNickname() + " ";

            count++;
        }

        logsCln = ":" + client.getNickname() + " = " + get_name() + " :" + clnNm + "\n";
        send(_client[i]->getFd(), logsCln.c_str(), logsCln.size(), 0);
    }
    else
    {
        std::string msg = ":" + client.getNickname() + " " + this->_name + " :You are already in this channel\r\n";
        send(client.getFd(), msg.c_str(), msg.length(), 0);
    }
}

void Channel::set_admin(Client &client)
{
    this->_admin.push_back(&client);
}

std::vector<Client *> &Channel::get_admin()
{
    return this->_admin;
}

std::string Channel::get_password()
{
    return this->_password;
}

std::string Channel::get_topic()
{
    return this->_topic;
}

std::vector<Client *> &Channel::get_client()
{
    return this->_client;
}

std::string Channel::get_name()
{
    return (this->_name);
}

size_t Channel::get_count()
{
    return _client.size();
}

void Channel::removeMember(size_t j, size_t k, Client *client)
{
    if (j >= 0 && j < _client.size())
    {
        std::string msgLift = ":" + client->getNickname() + " PART " + get_name() + "\n";
        _client.erase(_client.begin() + j);
        broadcast(*client, msgLift);
    }
    if (_count > 0)
        _count--;
    if (_admin.size() > 0 && (k >= 0 && k < _admin.size()))
    {
        _admin.erase(_admin.begin() + k);
        if (_admin.size() <= 0 && _client.size() > 0)
        {
            _admin.push_back(_client[0]);
        }
    }
}

void Channel::broadcast(Client &sender, const std::string &message)
{

    for (size_t i = 0; i < _client.size(); i++)
    {
        if (_client[i]->getNickname() != sender.getNickname())
            send(_client[i]->getFd(), message.c_str(), message.size(), 0);
    }
}

void Channel::setInviteFlag(bool flag)
{
    _inviteOnly = flag;
}

void Channel::setInvitedUsers(std::string user)
{
    this->_invitedUsers.push_back(user);
}

bool Channel::getInviteFlag()
{
    return this->_inviteOnly;
}

std::vector<std::string> Channel::invitedUsers()
{
    return (this->_invitedUsers);
}

void Channel::rm_rfOp(size_t index)
{
    if (_admin.size() > 0 && (index >= 0 && index < _admin.size()))
    {
        _admin.erase(_admin.begin() + index);
        if (_count != 0 && _count > 0)
            _admin.push_back(_client[0]);
    }
}

void Channel::removeFromInvite(size_t value)
{
    _invitedUsers.erase(_invitedUsers.begin() + value);
    return;
}

void Channel::setTopicFlag(bool flag)
{
    _setTopic = flag;
}

bool Channel::getTopicFlag()
{
    return this->_setTopic;
}

void Channel::setLimit(std::size_t num)
{
    _Limite = num;
}

void Channel::setLimitFlag(bool flag)
{
    this->_setLimit = flag;
}

std::size_t Channel::getLimit()
{
    return this->_Limite;
}

bool Channel::getLimitFlag()
{
    return this->_setLimit;
}