enum e_case_info
{
    CaseID,
    CasePrice[2],
    CaseIDItem,
    CasePrizeMax,
    CasePrize[70],
    CasePrizeAmount[70], 
    CaseShards[70]
};

new CaseInfo[6][e_case_info] =
{
    {9, 
        {149, 1}, 7892, 45, 
        {233, 233, 233, 3660, 3660, 3660, 3660, 7877, 7763, 7765, 7767, 7768, 7770, 7771, 233, 233, 233, 3660, 3660, 3660, 7839, 7890, 7824, 7841, 7769, 7762, 7903, 7904, 233, 3660, 3660, 7792, 7886, 7766, 7764, 7905, 7907, 233, 233, 233, 7191, 233, 7194, 7892, 7194},
        {100, 150, 200, 500000, 1000000, 2000000, 3000000, 1, 1, 1, 1, 1, 1, 1, 400, 500, 600, 5000000, 10000000, 20000000, 1, 1, 1, 1, 1, 1, 1, 1, 1400, 30000000, 40000000, 1, 1, 1, 1, 1, 1, 2500, 5000, 15000, 3, 1500, 100, 1, 50},
        {5,5,5,5,5,5,5,30,30,30,30,30,30,30,30,30,30,30,30,30,50,50,50,50,50,50,50,50,50,50,50,100,100,100,150,150,100,150,150,150,50,50,50,50,50}
    },
    
    {0, 
        {0, 0}, 7192, 19, 
        {4795, 4796, 4797, 5310, 5484, 5289, 7238, 7236, 7237, 7197, 7196, 7239, 7240, 4794, 7240, 7197, 7192, 7237, 7192},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1},
        {800,800,800,800,800,800,800,800,800,1200,1200,1200,1200,1200,1200,800,100,800,100}
    },
    
    {1, 
        {800, 0}, 7190, 66, 
        {233, 3660, 233, 3660, 233, 233, 3660, 3660, 7067, 233, 5794, 5797, 5799, 5851, 5373, 5342, 5374, 5377, 5116, 5121, 5123, 5182, 5140, 7068, 233, 3660, 1146, 628, 141, 1136, 1131, 7193, 771, 1126, 5795, 5499, 5128, 5798, 5807, 626, 5513, 5466, 5468, 5469, 5476, 5020, 3228, 5131, 5802, 7525, 4142, 3527, 1157, 7069, 3526, 5490, 5131, 7514, 3, 1024, 5425, 7190, 7194, 1159, 7190, 7194},
        {100, 3000000, 200, 5000000, 750, 800, 10000000, 20000000, 1, 1000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1200, 30000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 10, 10, 1, 1, 300, 1, 1, 100},
        {10,10,20,20,25,25,25,25,25,25,25,25,25,25,25,25,25,25,25,25,25,25,25,25,50,50,50,50,50,50,50,50,50,50,50,50,60,60,60,60,60,60,60,60,60,75,75,75,75,125,125,125,125,125,125,125,125,10,10,10,50,50,50,50,50}
    },
    
    {2, 
        {1000, 1}, 7191, 61, 
        {1146, 628, 141, 1136, 1131, 7193, 771, 1126, 1159, 772, 139, 1134, 774, 7195, 1147, 770, 2713, 1135, 1144, 773, 1145, 626, 3660, 3660, 3660, 624, 780, 781, 1130, 143, 1159, 5947, 3530, 625, 1154, 3528, 1153, 4142, 3527, 1157, 3526, 5316, 1158, 6370, 5682, 5319, 5680, 5308, 5490, 6216, 5318, 5486, 6214, 3533, 3532, 4795, 4797, 4794, 7194, 7191, 7194, 7191},
        {1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 5000000, 10000000, 20000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 500, 1, 300, 1},
        {200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,200,10,10,10,200,200,200,200,200,250,250,250,250,250,250,250,300,300,300,300,300,300,300,300,300,300,300,300,500,500,500,500,500,500,500,500,100,100,100,100,100}
    },
    
    {8, 
        {339, 1}, 7806, 58, 
        {1211, 984, 5820, 985, 983, 233, 233, 233, 233, 3660, 3660, 3660, 3660, 7811, 7814, 7774, 7801, 7848, 7825, 7441, 233, 233, 233, 3660, 3660, 7779, 7778, 7782, 7830, 7753, 7756, 7828, 7831, 7832, 7833, 7834, 233, 3660, 3660, 3660, 7798, 7796, 7819, 7841, 7780, 7829, 7761, 7752, 7835, 7836, 7837, 7838, 233, 7191, 233, 7194, 7806, 7194}, 
        {1, 1, 1, 1, 1, 50, 60, 100, 120, 1000000, 1500000, 2000000, 3000000, 1, 1, 1, 1, 1, 1, 1, 600, 500, 400, 10000000, 15000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1400, 70000000, 50000000, 40000000, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 15000, 2, 5000, 300, 1, 100},
        {5,5,5,5,5,5,5,5,5,5,5,5,5,10,10,10,10,10,10,10,10,10,10,10,10,25,25,25,25,25,25,25,25,25,25,25,25,25,25,25,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50,50}
    },
    {16,
        {500, 0}, 7955, 22,
        {233, 233, 233, 233, 233, 233, 3660, 3660, 3660, 7952, 1146, 628, 141, 1136, 1131, 771, 1126, 233, 233, 233, 6370, 6216},
        {200, 250, 300, 350, 400, 500, 5000000, 8000000, 10000000, 1, 1, 1, 1, 1, 1, 1, 1, 2500, 3000, 5000, 1, 1},
        {0, 0, 15, 0, 0, 0, 0, 0, 0, 15, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 30, 30}
    }
};


enum e_case_video_info
{
    cvCaseID,
    cvVideo[24]
};

new CaseVideoInfo[][e_case_video_info] =
{
    {0, "gold"},
    {1, "standart"},
    {2, "auto"},
    {9, "oldseason"},
    {10, "cilindri"},
    {11, "darkwork"},
    {12, "bandit"},
    {13, "streetstyle"},
    {14, "route13"},
    {16, "magicbox"},
    {17, "frost"},
    {8, "bp26"}
};

stock playerCaseViewer(playerid, id_case, type_open = 0)
{
    new bool:listed;
    new case_i = finder_caseID(id_case);
    new case_count;

    for(new i; i < sizeof(CaseVideoInfo); i++)
    {
        if(CaseVideoInfo[i][cvCaseID] == id_case)
        {
            listed = true;
            break;
        }
    }
    if(!listed || case_i == -1)
        return sendAlert(playerid, 2, "Кейсы", "Этот кейс ещё не настроен на сервере", 3500);

    for(new i; i < 3; i++)
        if(pTemp[playerid][tCasePrizes][i] != -1)
            return false;

    pTemp[playerid][tCaseID] = id_case;
    if(case_i != -1)
        case_count = GetCount(playerid, CaseInfo[case_i][CaseIDItem]);

    global_str[0] = EOS;
    f(global_str, sizeof(global_str), "{\"caseId\":%d,\"count\":%d,\"current\":%d,\"total\":2000,\"legendary\":1,\"price\":-1}", id_case, case_count, 0);

    switch(GetPlayerLauncher(playerid))
    {
        case 1:
        {
            if(!type_open)
            {
                executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[ null ]');");
                executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[false,true]');");
                executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
                executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"OpenCase\"]');");
                executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[true,true]');");
                executeEvent(playerid, 0, "console.log('cursor: 1, app: 101');");
                hidePlayerHud(playerid);
            }
            executeEvent(playerid, 0, (str_f("window.executeEvent('openCase.initializeMainInfo', `[%s]`);", global_str)));
            executeEvent(playerid, 0, "window.executeEvent('openCase.selectScreen', '[\"main\"]');");
            executeEvent(playerid, 0, "window.executeEvent('openCase.updatedGauranteedProgresses', '[0]');");
        }
        case 2:
        {
            eventMobile(playerid, {114, 0}, global_str);
        }
    }

    cursorPlayer(playerid, GetPlayerLauncher(playerid) != 2 ? 101 : 114, true);

    for(new i; i < 3; i++)
        pTemp[playerid][tCasePrizes][i] = -1;
    return true;
}

stock finder_caseID(case_id)
{
    for(new i; i < sizeof(CaseInfo); i++)
    {
        if(CaseInfo[i][CaseID] != case_id)
            continue;
        return i;
    }
    return -1;
}

forward Case_SendRewardsResult(playerid, accountid, case_id);

public Case_SendRewardsResult(playerid, accountid, case_id)
{
    static reward_json[1024], reward_entry[96], event_payload[1200];
    new case_i, reward_count;

    if(playerid < 0 || playerid >= MAX_PLAYERS)
        return 0;
    if(!IsPlayerConnected(playerid) || !pTemp[playerid][tAuthorized] || PI[playerid][pID] != accountid)
        return 0;
    if(pTemp[playerid][tCaseID] != case_id)
        return 0;

    case_i = finder_caseID(case_id);
    if(case_i == -1)
        return 0;

    reward_json[0] = EOS;
    for(new i; i < 3; i++)
    {
        new prize_index = pTemp[playerid][tCasePrizes][i];
        if(prize_index < 0 || prize_index >= CaseInfo[case_i][CasePrizeMax])
            continue;

        format(reward_entry, sizeof(reward_entry), "{\"item\":%d,\"count\":%d}", CaseInfo[case_i][CasePrize][prize_index], CaseInfo[case_i][CasePrizeAmount][prize_index]);
        if(reward_count)
            strcat(reward_json, ",", sizeof(reward_json));
        strcat(reward_json, reward_entry, sizeof(reward_json));
        reward_count++;
    }

    if(!reward_count)
        return 0;

    format(event_payload, sizeof(event_payload), "window.executeEvent('openCase.initializeRewards', `[[%s]]`);", reward_json);

    switch(GetPlayerLauncher(playerid))
    {
        case 1:
            executeEvent(playerid, 0, event_payload);
        case 2:
            eventMobile(playerid, {114, 1}, (str_f("[[%s]]", reward_json)));
    }
    return 1;
}

stock BattlePassCaseSendRewards(playerid)
{
    static case_video[24];
    new case_id = pTemp[playerid][tCaseID];
    format(case_video, sizeof(case_video), "standart");

    for(new i; i < sizeof(CaseVideoInfo); i++)
    {
        if(CaseVideoInfo[i][cvCaseID] != case_id)
            continue;
        format(case_video, sizeof(case_video), "%s", CaseVideoInfo[i][cvVideo]);
        break;
    }

    switch(GetPlayerLauncher(playerid))
    {
        case 1:
            executeEvent(playerid, 0, (str_f("window.executeEvent('openCase.selectVideo', `[\"%s\"]`);", case_video)));
        case 2:
            eventMobile(playerid, {114, 4}, case_video);
    }

    if(!SetTimerEx("Case_SendRewardsResult", 5000, false, "iii", playerid, PI[playerid][pID], case_id))
        return Case_SendRewardsResult(playerid, PI[playerid][pID], case_id);
    return true;
}

cmd:cases(playerid)
{
    if(!pTemp[playerid][tAuthorized])
        return false;
    return playerCaseViewer(playerid, 9, 0);
}

cmd:case_open(playerid)
{
    return playerCaseViewer(playerid, 9, 0);
}

cmd:magicbox(playerid)
{
    if(!pTemp[playerid][tAuthorized])
        return false;
    return playerCaseViewer(playerid, 16, 0);
}
