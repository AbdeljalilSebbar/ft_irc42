#include "../serverSide/server.hpp"
#include "../clientSide/client.hpp"
#include "../channel/Channel.hpp"

void ft_split(std::vector<std::string> &channels, std::vector<std::string> &keys, const std::vector<std::string> &args)
{
    std::stringstream ss_channels(args[0]);
    std::string chan;

    while (getline(ss_channels, chan, ','))
        channels.push_back(chan);

    if (args.size() >= 2)
    {
        std::stringstream ss_keys(args[1]);
        std::string ky;

        while (getline(ss_keys, ky, ','))
            keys.push_back(ky);
    }
}

bool valideChannelName(const std::string &name)
{
    if (name[0] != '#')
        return (false);
    return (true);
}

int ft_fn(std::vector<Channel> &group, std::string &str)
{
    int check = 0;
    size_t i = 0;
    while (i < group.size())
    {
        if (group[i].get_name() == str)
            check = 1;
        i++;
    }
    return check;
}

int check_password(std::string password, std::string key)
{
    if (password != key)
        return 1;
    return 0;
}
void Server::handleJoin(Client *client, std::vector<std::string> &args, std::vector<Channel> &group, std::vector<Client *> users)
{
    (void)users;
    if (!client->isRegistered())
    {
        sendReply(client, "451 ", " :You have not registered");
        return;
    }

    if (args.empty())
    {
        sendReply(client, "461 ", " JOIN :Not enough parameters");
        return;
    }

    if (args.size() == 1 && args[0] == "0")
    {
        std::size_t i = 0;
        while (i < group.size())
        {
            std::size_t j = 0;
            std::size_t k = 0;

            std::vector<Client *> adminName = group[i].get_admin();
            std::vector<Client *> clientName = group[i].get_client();

            while (j < clientName.size())
            {
                if (clientName[j]->getNickname() == client->getNickname())
                {
                    while (k < adminName.size())
                    {
                        if (adminName[k]->getNickname() == client->getNickname())
                            break;
                        k++;
                    }
                    break;
                }
                j++;
            }

            group[i].removeMember(j, k, client);
            i++;
        }
        i = 0;
        while (i < group.size())
        {
            if (group[i].get_count() == 0)
            {
                group.erase(group.begin() + i);
                i = -1;
            }
            i++;
        }

        return;
    }

    std::vector<std::string> channels;
    std::vector<std::string> keys;

    ft_split(channels, keys, args);

    for (size_t i = 0; i < channels.size(); i++)
    {
        if (!valideChannelName(channels[i]))
        {
            sendReply(client, "403", channels[i] + " :No such channel");
            continue;
        }

        std::string key = "";
        if (i < keys.size())
            key = keys[i];
        if (ft_fn(group, channels[i]) == 0)
        {
            group.push_back(Channel(channels[i]));
            group.back().set_password(key);
            group.back().set_admin(*client);
            group.back().add_mumber(*client);
        }
        else
        {
            std::size_t j = 0;

            while (j < group.size())
            {
                if (group[j].get_name() == channels[i])
                {
                    if (group[j].getLimitFlag() == true)
                    {
                        if (group[j].getLimit() < group[j].get_client().size() + 1)
                        {
                            sendReply(client, "471", "not enough channel limited");
                            return;
                        }
                    }
                    std::string password = group[j].get_password();
                    size_t count = 0;
                    if (check_password(password, key) == 0)
                    {
                        bool isInvited = false;
                        if (group[j].getInviteFlag() == true)
                        {
                            while (count < group[j].invitedUsers().size())
                            {
                                if (client->getNickname() == group[j].invitedUsers()[count])
                                {
                                    isInvited = true;
                                    break;
                                }
                                count++;
                            }
                        }
                        size_t x2 = 0;
                        bool flagIsExitst = false;
                        while (x2 < group[j].get_client().size())
                        {
                            if (group[j].get_client()[x2]->getNickname() == client->getNickname())
                            {
                                flagIsExitst = true;
                                break;
                            }
                            x2++;
                        }

                        if (isInvited == true)
                        {
                            group[j].add_mumber(*client);
                            group[j].removeFromInvite(count);
                            if (flagIsExitst == false)
                            {
                                std::string msgBrd = client->getNickname() + " joining the channel " + group[j].get_name() + "\n";
                                group[j].broadcast(*client, msgBrd);
                            }
                        }
                        else if (group[j].getInviteFlag() == false)
                        {
                            group[j].add_mumber(*client);
                            if (flagIsExitst == false)
                            {
                                std::string msgBrd = client->getNickname() + " joining the channel " + group[j].get_name() + "\n";
                                group[j].broadcast(*client, msgBrd);
                            }
                        }
                        else
                        {
                            std::string msg = ":" + client->getNickname() + " " + group[j].get_name() + " :Cannot join channel (+i)\r\n";
                            send(client->getFd(), msg.c_str(), msg.size(), 0);
                        }
                    }
                    else
                    {
                        std::string errorMsg = ":irc.server 475 " + client->getNickname() + " " + channels[i] + " :Incorrect Password\r\n";
                        send(client->getFd(), errorMsg.c_str(), errorMsg.length(), 0);
                    }
                    break;
                }
                j++;
            }
        }
    }
}