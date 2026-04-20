#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"

bool isChannel(std::string name)
{
    if (name[0] != '#')
        return (false);
    return (true);
}

void Server::handleInvite(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, std::vector<Client *> users)
{
    if (!client->isRegistered())
    {
        sendReply(client, "451", " :You have not registered");
        return;
    }

    if (args.size() < 2)
    {
        sendReply(client, "461", "INVITE :Not enough parameters");
        return;
    }

    std::string targetNick = args[0];
    std::string channelName = args[1];

    if (!isChannel(channelName))
    {
        sendReply(client, "403", " :No such channel");
        return;
    }

    size_t i = 0;
    int found_cls = 0;
    int found_chn = 0;
    int client_registred = 0;
    while (i < group.size())
    {
        found_cls = 0;
        if (channelName == group[i].get_name())
        {
            found_chn = 1;
            size_t j = 0;
            while (j < group[i].get_client().size())
            {
                if (found_cls == 0 && client->getNickname() == group[i].get_client()[j]->getNickname())
                {
                    found_cls = 1;
                }
                if (targetNick == group[i].get_client()[j]->getNickname() && found_cls == 1)
                {
                    std::string msg = " " + targetNick + " " + channelName + " :User is already on that channel";
                    sendReply(client, "443", msg);
                    return;
                }
                if (targetNick == group[i].get_client()[j]->getNickname())
                {
                    client_registred = 1;
                }
                j++;
            }
            if (found_cls == 0)
            {
                std::string msg = " " + channelName + " :You're not on that channel";
                sendReply(client, "442", msg);
                return;
            }
            for (std::vector<Client *>::iterator it = users.begin(); it != users.end(); ++it)
            {
                if ((*it)->isRegistered())
                {
                    if (((*it)->getNickname() == targetNick))
                    {
                        std::string inviteMsg = ": !" + client->getUsername() + " INVITE " + targetNick +
                                                " :" + channelName + "\r\n";

                        send((*it)->getFd(), inviteMsg.c_str(), inviteMsg.length(), 0);
                        group[i].setInvitedUsers(targetNick);
                        std::string rplInviting = targetNick + " " + channelName;
                        sendReply(client, "341", rplInviting);
                        return;
                    }
                }
            }
        }
        i++;
    }
    if (client_registred == 0)
    {
        std::string msg = " " + targetNick + " :No such nick";
        sendReply(client, "401", msg);
        return;
    }
    if (found_chn == 0)
    {
        std::string msg = " " + channelName + " :No such channel";
        sendReply(client, "403", msg);
    }
}