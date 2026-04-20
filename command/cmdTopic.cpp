#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"
#include "../channel/Channel.hpp"

int check_is_exists_channel(std::string &_Channel_name, std::vector<Channel> &group)
{
    for (size_t i = 0; i < group.size(); i++)
    {
        if (_Channel_name == group[i].get_name())
        {
            return (1);
        }
    }
    return (0);
}

static int check_is_suer_is_in_channel(std::string &_Channel_name, std::vector<Channel> &group, const std::string &user)
{
    size_t i = 0;
    int _user_in_ = 0;

    for (i = 0; i < group.size(); i++)
        if (_Channel_name == group[i].get_name())
            break;

    if (i != group.size())
    {
        std::vector<Client *> clients;
        clients = group[i].get_client();
        for (size_t i = 0; i < clients.size(); i++)
        {
            if (user == clients[i]->getNickname())
            {
                _user_in_ = 1;
                break;
            }
        }
    }
    return (_user_in_);
}

static int check_is_suer_is_the_operator(std::string &_Channel_name, std::vector<Channel> &group, const std::string &user)
{
    size_t i = 0;
    int _is_operator_ = 0;

    for (i = 0; i < group.size(); i++)
        if (_Channel_name == group[i].get_name())
            break;

    if (i != group.size())
    {
        std::vector<Client *> _admins = group[i].get_admin();
        for (size_t i = 0; i < _admins.size(); i++)
        {
            if (user == _admins[i]->getNickname())
            {
                _is_operator_ = 1;
                return (_is_operator_);
            }
        }
    }
    return (_is_operator_);
}

void ft_broadcast(std::string &_Channel_name, std::vector<Channel> &group, Client *client, const std::string _topic)
{
    for (size_t i = 0; i < group.size(); i++)
    {
        if (_Channel_name == group[i].get_name())
        {
            if (!_topic.empty())
                group[i].broadcast(*client, _topic);
            break;
        }
    }
}

void Server::handleTopic(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, int flag)
{
    std::string _channel_name;
    static std::string _topic = "";

    if (!client->isRegistered())
    {
        sendReply(client, "451", " :You have not registered");
        return;
    }

    if (args.empty())
    {
        sendReply(client, "461", " INVITE :Not enough parameters");
        return;
    }

    _channel_name = args[0]; 
    if (args.size() >= 2)
    {
        for (size_t count = 0; count < group.size(); count++)
        {

            if (_channel_name == group[count].get_name())
            {
                if (check_is_exists_channel(_channel_name, group)                              
                    && check_is_suer_is_in_channel(_channel_name, group, client->getNickname())
                    && check_is_suer_is_the_operator(_channel_name, group, client->getNickname())) 
                {
                    _topic = args[1];
                }

                if (group[count].getTopicFlag() == true && check_is_suer_is_the_operator(_channel_name, group, client->getNickname()) == 0)
                {
                    break;
                }
                if (group[count].getTopicFlag() == false && check_is_suer_is_in_channel(_channel_name, group, client->getNickname()) == 1)
                {
                    _topic = args[1];
                    break;
                }
            }
        }
    }
    int x = 0;
    for (size_t x = 0; x < group.size(); x++)
    {
        if (_channel_name == group[x].get_name())
            break;
    }
    if (args.size() == 1)
    {
        if (check_is_exists_channel(_channel_name, group))
        {
            if (!check_is_suer_is_in_channel(_channel_name, group, client->getNickname()))
            {
                sendReply(client, "442", ":You're not on that channel");
                return;
            }
            else
            {
                if (flag)
                {
                    flag = 0;
                    if (!check_is_suer_is_in_channel(_channel_name, group, client->getNickname()))
                    {
                        sendReply(client, "442", ":You're not on that channel");
                        return;
                    }
                    if (!check_is_suer_is_the_operator(_channel_name, group, client->getNickname()) && group[x].getTopicFlag() == true)
                    {
                        sendReply(client, "482", ":You're not channel operator");
                        return;
                    }
                    _topic = "";
                    ft_broadcast(_channel_name, group, client, _topic);
                }
                else
                {
                    if (!_topic.empty())
                        write(client->getFd(), _topic.c_str(), strlen(_topic.c_str()));
                    else
                        sendReply(client, "331", ":No topic is set");
                }
            }
        }
        else
        {
            sendReply(client, "403", ":No such channel");
            return;
        }
    }

    else
    {
        if (check_is_exists_channel(_channel_name, group))
        {
            if (!check_is_suer_is_in_channel(_channel_name, group, client->getNickname()))
            {
                sendReply(client, "442", ":You're not on that channel\n");
                return;
            }
            if (!check_is_suer_is_the_operator(_channel_name, group, client->getNickname()) && group[x].getTopicFlag() == true)
            {
                sendReply(client, "482", ":You're not channel operator");
                return;
            }
            else
            {
                _topic = args[1] + "\n";
                ft_broadcast(_channel_name, group, client, _topic);
            }
        }
        else
        {
            sendReply(client, "403", ":No such channel");
            return;
        }
    }
}
