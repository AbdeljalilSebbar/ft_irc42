#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

void splitByComma(std::vector<std::string> &targets, std::string &fparameter)
{
    std::string tg;
    std::stringstream ss_fparameter(fparameter);

    while (getline(ss_fparameter, tg, ','))
        targets.push_back(tg);
}

static bool isChannel(std::string name)
{
    if (name[0] != '#')
        return (false);
    return (true);
}

void Server::handlePrivmsg(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, std::vector<Client *> users)
{
    if (!client->isRegistered())
    {
        sendReply(client, "451", " :You have not registered");
        return;
    }
    if (args.empty())
    {
        sendReply(client, "411", " :No recipient given (PRIVMSG)");
        return;
    }
    if (args.size() < 2)
    {
        sendReply(client, "412", " :No text to send");
        return;
    }

    std::vector<std::string> targets;
    std::vector<std::string> _channels;
    std::vector<std::string> _users;

    splitByComma(targets, args[0]);

    for (size_t i = 0; i < targets.size(); i++)
    {
        if (isChannel(targets[i]))
            _channels.push_back(targets[i]);
        else
            _users.push_back(targets[i]);
    }

    std::string message;

    for (size_t i = 1; i < args.size(); i++)
    {
        if (i > 1)
            message += " ";
        message += args[i];
    }

    size_t i = 0;
    message += "\n";
    while (i < _users.size())
    {
        if (_users[i] == "HelperBot") 
		{
			std::string botResponse = this->bootAction(client, message);
			std::string msg = ":HelperBot PRIVMSG " + client->getNickname() + " :" + botResponse;
			send(client->getFd(), msg.c_str(), msg.size(), 0);
			i++;
			continue ;
		}
        int found = 0;
        for (std::vector<Client *>::iterator it = users.begin(); it != users.end(); ++it)
        {
            if ((*it)->isRegistered())
            {
                if ((*it)->getNickname() == _users[i])
                {
                    found = 1;
                    std::string msg = ":" + client->getNickname() + " PRIVMSG " + (*it)->getNickname() + " :" + message;
                    send((*it)->getFd(), msg.c_str(), msg.size(), 0);
                    break;
                }
            }
        }
        if (found == 0)
        {
            std::string errmsg = _users[i] + " :No such nick";
            sendReply(client, "401", errmsg);
        }
        i++;
    }

    i = 0;
    while (i < _channels.size())
    {
        size_t j = 0;
        int flag = 0;
        int clientChannelValide = 0;
        while (j < group.size())
        {
            if (group[j].get_name() == _channels[i])
            {
                size_t count = 0;
                while (count < group[j].get_count())
                {
                    if (client->getNickname() == group[j].get_client()[count]->getNickname())
                    {
                        clientChannelValide = 1;
                        break;
                    }
                    count++;
                }
                flag = 1;
                if (clientChannelValide == 1)
                {
                    std::string channelMsg = ":" + client->getNickname() + " PRIVMSG " + _channels[i] + " :" + message;
                    group[j].broadcast(*client, channelMsg);
                    break;
                } 
            }
            j++;
        }

        if(flag == 0)
        {
            std::string errmsgChanel = _channels[i] + " :No such Channel";
            sendReply(client, "403", errmsgChanel);
        }
        if (clientChannelValide == 0 && flag == 1)
        {
            std::string errmsgChanel = _channels[i] + " :Cannot send to channel";
            sendReply(client, "404", errmsgChanel);
        }
            
        i++;
    }
}