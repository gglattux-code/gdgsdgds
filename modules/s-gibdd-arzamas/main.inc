new GIBDD_StorageCP = -1;
new Text3D:GIBDD_StorageLabel = Text3D:INVALID_3DTEXT_ID;
new GIBDD_HRActor = -1;
new Text3D:GIBDD_HRLabel = Text3D:INVALID_3DTEXT_ID;
new GIBDD_WorkSkin[MAX_PLAYERS];
new GIBDD_PreviewSkin[MAX_PLAYERS];
new GIBDD_SelectedSkin[MAX_PLAYERS];
new GIBDD_SelectedDivision[MAX_PLAYERS];
new GIBDD_Division[MAX_PLAYERS];
new GIBDD_Merit[MAX_PLAYERS];
new GIBDD_MeritStreak[MAX_PLAYERS];
new GIBDD_MeritDay[MAX_PLAYERS];
new GIBDD_MeritSpent[MAX_PLAYERS];
new GIBDD_CrimePoints[MAX_PLAYERS];
new GIBDD_Loaded[MAX_PLAYERS];
new GIBDD_InputMode[MAX_PLAYERS];
new GIBDD_WantedTarget[MAX_PLAYERS][MAX_PLAYERS];
new GIBDD_WantedCount[MAX_PLAYERS];
new GIBDD_TicketOfficer[MAX_PLAYERS];
new GIBDD_TicketAmount[MAX_PLAYERS];
new GIBDD_TicketCrime[MAX_PLAYERS];
new GIBDD_StorageOpen[MAX_PLAYERS];
new GIBDD_PromptState[MAX_PLAYERS];
new GIBDD_OriginalSkin[MAX_PLAYERS];
new GIBDD_DivisionName[4][36] = {
    "\xd1\xcb",
    "\xdd\xca\xd6",
    "\xce\xd0\xd7",
    "\xd1\xce\xc1\xd0"
};
new const GIBDD_DivisionCapacity[4] = {47,15,500,91};
new const GIBDD_UniformIds[8] = {445,446,447,448,449,452,453,454};
new const GIBDD_UniformSkins[8] = {284,281,282,17,184,979,980,978};

forward GIBDD_LoadData(playerid, accountid);
public GIBDD_LoadData(playerid, accountid)
{
    if(!IsPlayerConnected(playerid) || PI[playerid][pID] != accountid) return 0;
    if(cache_num_rows())
    {
        cache_get_value_name_int(0, "work_skin", GIBDD_WorkSkin[playerid]);
        cache_get_value_name_int(0, "division", GIBDD_Division[playerid]);
        cache_get_value_name_int(0, "merit", GIBDD_Merit[playerid]);
        cache_get_value_name_int(0, "merit_streak", GIBDD_MeritStreak[playerid]);
        cache_get_value_name_int(0, "merit_day", GIBDD_MeritDay[playerid]);
        cache_get_value_name_int(0, "merit_spent", GIBDD_MeritSpent[playerid]);
        cache_get_value_name_int(0, "crime_points", GIBDD_CrimePoints[playerid]);
    }
    GIBDD_Loaded[playerid] = true;
    if(GIBDD_IsMember(playerid) && TeamDuty{playerid} && GIBDD_WorkSkin[playerid] > 0) SetPlayerSkinEx(playerid, GIBDD_WorkSkin[playerid]);
    return 1;
}

stock GIBDD_Init()
{
    mysql_tquery(mysql, "CREATE TABLE IF NOT EXISTS `gibdd_arzamas` (`account_id` INT NOT NULL, `work_skin` INT NOT NULL DEFAULT 0, `division` INT NOT NULL DEFAULT 0, `merit` INT NOT NULL DEFAULT 0, `merit_streak` INT NOT NULL DEFAULT 0, `merit_day` INT NOT NULL DEFAULT 0, `merit_spent` INT NOT NULL DEFAULT 0, `crime_points` INT NOT NULL DEFAULT 0, PRIMARY KEY (`account_id`)) ENGINE=InnoDB DEFAULT CHARSET=utf8mb4");
    GIBDD_StorageCP = CreateDynamicCP(-21.1125, -6.8965, 1601.0000, 1.0, 11, 3);
    GIBDD_StorageLabel = CreateDynamic3DTextLabel("\xd1\xea\xeb\xe0\xe4 \xe3\xee\xf0\xee\xe4\xf1\xea\xee\xe9 \xef\xee\xeb\xe8\xf6\xe8\xe8\n\n{FFFFFF}\xc2\xf1\xf2\xe0\\xed\xfc\xf2\xe5 \xed\xe0 \xec\xe5\xf1\xf2\xee, \xf7\xf2\xee\xe1\xfb \xee\xf2\xea\xf0\xfb\xf2\xfc \xf1\xea\xeb\xe0\xe4", 0xFAAC58FF, -21.1125, -6.8965, 1602.0000, 4.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 11, 3);
    GIBDD_HRActor = CreateDynamicActor(282, -18.5825, -3.3981, 1601.0000, 309.2608, true, 100.0, 11, 3);
    GIBDD_HRLabel = CreateDynamic3DTextLabel("\xca\xe0\xe4\xf0\xee\xe2\xfb\xe9 \xe0\xe3\xe5\xed\xf2: \xcc\xe8\xf5\xe0\xe8\xeb\n{FFFFFF}\xca\xe0\xe4\xf0\xee\xe2\xee\xe5 \xe0\xe3\xe5\xed\xf2\xf1\xf2\xe2\xee", 0xC7AB65FF, -18.5825, -3.3981, 1602.3000, 10.0, INVALID_PLAYER_ID, INVALID_VEHICLE_ID, 0, 11, 3);
    return 1;
}

stock GIBDD_SaveData(playerid)
{
    if(!GIBDD_Loaded[playerid] || PI[playerid][pID] <= 0) return 0;
    mysql_tquery(mysql, (str_f("INSERT INTO `gibdd_arzamas` (`account_id`,`work_skin`,`division`,`merit`,`merit_streak`,`merit_day`,`merit_spent`,`crime_points`) VALUES (%d,%d,%d,%d,%d,%d,%d,%d) ON DUPLICATE KEY UPDATE `work_skin`=VALUES(`work_skin`),`division`=VALUES(`division`),`merit`=VALUES(`merit`),`merit_streak`=VALUES(`merit_streak`),`merit_day`=VALUES(`merit_day`),`merit_spent`=VALUES(`merit_spent`),`crime_points`=VALUES(`crime_points`)", PI[playerid][pID], GIBDD_WorkSkin[playerid], GIBDD_Division[playerid], GIBDD_Merit[playerid], GIBDD_MeritStreak[playerid], GIBDD_MeritDay[playerid], GIBDD_MeritSpent[playerid], GIBDD_CrimePoints[playerid])));
    return 1;
}

stock GIBDD_Notify(playerid, const type[], const title[], const description[], duration = 2500)
{
    executeEvent(playerid, 0, (str_f("window.executeEvent('cef.addNotification', JSON.stringify([{\"type\":\"%s\",\"title\":\"%s\",\"description\":\"%s\",\"duration\":%d}]));", type, title, description, duration)));
    return 1;
}

stock GIBDD_IsMember(playerid)
{
    return PI[playerid][pMember][0] == TEAM_ARSPOLICE && GetTeamID(playerid) == TEAM_ARSPOLICE;
}

stock GIBDD_IsInBuilding(playerid)
{
    return GetPlayerInterior(playerid) == 3 && GetPlayerVirtualWorld(playerid) == 11;
}

stock GIBDD_ShowMerit(playerid)
{
    new body[900];
    format(body, sizeof(body), "{FFFFFF}\xc7\xe0 \xef\xf0\xee\xff\xe2\xeb\xe5\xed\xe8\xe5 \xe0\xea\xf2\xe8\xe2\xed\xee\xf1\xf2\xe8 \xe2\xee \xf4\xf0\xe0\xea\xf6\xe8\xe8 \xe8 \xef\xf0\xe8 \xe2\xfb\xef\xee\xeb\xed\xe5\xed\xe8\xe8\n\xe7\xe0\xe4\xe0\xed\xe8\xe9 \xe2\xfb \xec\xee\xe6\xe5\xf2\xe5 \xe7\xe0\xf0\xe0\xe1\xee\xf2\xe0\xf2\xfc {FDCF28}\xee\xf7\xea\xe8 \xe4\xee\xe1\xeb\xe5\xf1\xf2\xe8{FFFFFF}.\n\n\xd1\xe5\xe9\xf7\xe0\xf1 \xf3 \xe2\xe0\xf1 {FF8C00}%d / 100{FFFFFF} \xee\xf7\xea\xee\xe2.\n\xc7\xe0 \xef\xee\xf1\xeb\xe5\xe4\xed\xe8\xe5 \xf1\xf3\xf2\xea\xe8 \xe2\xfb \xe7\xe0\xf0\xe0\xe1\xee\xf2\xe0\xeb\xe8 {FF8C00}%d \xee\xf7\xea\xee\xe2{FFFFFF}, \xe1\xfb\xeb\xee \xe0\xe2\xf2\xee\xec\xe0\xf2\xe8\xf7\xe5\xf1\xea\xe8 \xf1\xef\xe8\xf1\xe0\xed\xee {FF8C00}%d{FFFFFF}.\n\n\xc8\xf1\xef\xee\xeb\xfc\xe7\xf3\xe9\xf2\xe5 \xea\xee\xec\xe0\xed\xe4\xf3 {FF8C00}/time{FFFFFF} \xe4\xeb\xff \xef\xf0\xee\xf1\xec\xee\xf2\xf0\xe0 \xf1\xe2\xee\xe8\xf5 \xee\xf7\xea\xee\xe2.\n\n\xd1\xef\xee\xf1\xee\xe1\xfb \xef\xee\xeb\xf3\xf7\xe5\xed\xe8\xff: \xed\xe0\xf5\xee\xe6\xe4\xe5\xed\xe8\xe5 \xed\xe0 \xe1\xeb\xee\xea\xef\xee\xf1\xf2\xf3, \xf4\xf0\xe0\xea\xf6\xe8\xee\xed\xed\xfb\xe5 \xe7\xe0\xe4\xe0\xed\xe8\xff, \xf3\xf1\xef\xe5\xf8\xed\xfb\xe9 \xe0\xf0\xe5\xf1\xf2, \xee\xe1\xfb\xf1\xea, \xee\xef\xeb\xe0\xf2\xe0 \xf8\xf2\xf0\xe0\xf4\xe0, \xef\xf0\xe8\xe1\xfb\xf2\xe8\xe5 \xed\xe0 \xe2\xfb\xe7\xee\xe2, \xf8\xf2\xf0\xe0\xf4\xf1\xf2\xee\xff\xed\xea\xe0 \xe8 \xf0\xe0\xe4\xe0\xf0.\n\n{FF8C00}100 \xee\xf7\xea\xee\xe2{FFFFFF} \xe4\xee\xe1\xeb\xe5\xf1\xf2\xe8 \xe4\xe0\xfe\xf2 \xee\xe4\xe8\xed \xee\xf1\xee\xe1\xfb\xe9 \xef\xf0\xe5\xe4\xec\xe5\xf2: \xe3\xf0\xe0\xec\xee\xf2\xe0, \xe1\xeb\xe0\xe3\xee\xe4\xe0\xf0\xf1\xf2\xe2\xe5\xed\xed\xee\xe5 \xef\xe8\xf1\xfc\xec\xee \xe8\xeb\xe8 \xe7\xed\xe0\xea \xee\xf2\xeb\xe8\xf7\xe8\xff.", GIBDD_Merit[playerid], GIBDD_MeritDay[playerid], GIBDD_MeritSpent[playerid]);
    return SPD(playerid, 0, DIALOG_STYLE_MSGBOX, "{F15F2C}\xd1\xe8\xf1\xf2\xe5\xec\xe0 \xe4\xee\xe1\xeb\xe5\xf1\xf2\xe8", body, "\xc7\xe0\xea\xf0\xfb\xf2\xfc", "");
}

stock GIBDD_OpenLocker(playerid)
{
    if(!GIBDD_IsMember(playerid) || !GIBDD_IsInBuilding(playerid)) return 0;
    if(!TeamDuty{playerid}) return SPD(playerid, 722, DIALOG_STYLE_LIST, "{F15F2C}", "- \xcf\xe5\xf0\xe5\xee\xe4\xe5\xf2\xfc \xe2 {31853A}\xf0\xe0\xe1\xee\xf7\xf3\xfe{FFFFFF} \xf4\xee\xf0\xec\xf3\n\n{FDCF28}\xd1\xe8\xf1\xf2\xe5\xec\xe0 \xe4\xee\xe1\xeb\xe5\xf1\xf2\xe8{FFFFFF}", "\xc4\xe0\xeb\xe5\xe5", "\xc7\xe0\xea\xf0\xfb\xf2\xfc");
    return SPD(playerid, 722, DIALOG_STYLE_LIST, "{F15F2C}", "- \xcf\xe5\xf0\xe5\xee\xe4\xe5\xf2\xfc \xe2 {31853A}\xf1\xe2\xee\xfe{FFFFFF} \xee\xe4\xe5\xe6\xe4\xf3\n- \xcd\xe0\xf1\xf2\xf0\xee\xe8\xf2\xfc \xf1\xe2\xee\xfe {31853A}\xf0\xe0\xe1\xee\xf7\xf3\xfe{FFFFFF} \xf4\xee\xf0\xec\xf3\n\n{FDCF28}\xd1\xe8\xf1\xf2\xe5\xec\xe0 \xe4\xee\xe1\xeb\xe5\xf1\xf2\xe8{FFFFFF}", "\xc4\xe0\xeb\xe5\xe5", "\xc7\xe0\xea\xf0\xfb\xf2\xfc");
}

stock GIBDD_OpenUniform(playerid)
{
    if(!GIBDD_IsMember(playerid) || !TeamDuty{playerid}) return 0;
    GIBDD_PreviewSkin[playerid] = GIBDD_WorkSkin[playerid] > 0 ? GIBDD_WorkSkin[playerid] : ((PI[playerid][pSex] == 2) ? GOrgSkins[TEAM_ARSPOLICE][PI[playerid][pRank]] : MOrgSkins[TEAM_ARSPOLICE][PI[playerid][pRank]]);
    GIBDD_SelectedSkin[playerid] = -1;
    executeEvent(playerid, 0, "window.executeEvent('event.shop.reset.selectedCategory', '[1]');");
    executeEvent(playerid, 0, "window.executeEvent('event.shop.reset.selectedCategory', '[2]');");
    executeEvent(playerid, 0, "window.executeEvent('event.shop.reset.selectedCategory', '[3]');");
    executeEvent(playerid, 0, "window.executeEvent('event.shop.reset.selectedCategory', '[4]');");
    executeEvent(playerid, 0, "window.executeEvent('event.shop.tabs.initialize', '[{\"title\":\"\xd0\xe0\xe7\xe4\xe5\xe2\xe0\xeb\xea\xe0\",\"description\":\"\xc7\xe4\xe5\xf1\xfc \xe2\xfb \xec\xee\xe6\xe5\xf2\xe5 \xed\xe0\xf1\xf2\xf0\xee\xe8\xf2\xfc \xf1\xe2\xee\xfe \xf0\xe0\xe1\xee\xf7\xf3\xfe \xee\xe4\xe5\xe6\xe4\xf3\",\"allIsFree\":true,\"tabs\":[{\"id\":0,\"title\":\"\xd4\xee\xf0\xec\xe0\"},{\"id\":1,\"title\":\"\xc2\xe5\xf0\xf5\"},{\"id\":2,\"title\":\"\xcd\xe8\xe7\"},{\"id\":3,\"title\":\"\xce\xe1\xf3\xe2\xfc\"},{\"id\":4,\"title\":\"\xc4\xee\xef\xee\xeb\xed\xe8\xf2\xe5\xeb\xfc\xed\xee\"}]}]');");
    executeEvent(playerid, 0, "window.executeEvent('event.shop.items.initialize', '[{\"0\":[{\"id\":445,\"img\":\"dps1\",\"title\":\"Полиция 1 (id: 284)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]},{\"id\":446,\"img\":\"pps1\",\"title\":\"Полиция 3 (id: 281)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]},{\"id\":447,\"img\":\"pps2\",\"title\":\"Полиция 2 (id: 282)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]},{\"id\":448,\"img\":\"pps3\",\"title\":\"Полиция 5 (id: 17)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]},{\"id\":449,\"img\":\"rosgvard\",\"title\":\"Полиция 6 (id: 184)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]},{\"id\":452,\"img\":\"maftur\",\"title\":\"Следственный комитет (муж.) (id: 979)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]},{\"id\":453,\"img\":\"stmaf\",\"title\":\"Криминалистический отдел (муж.) (id: 980)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]},{\"id\":454,\"img\":\"kolek\",\"title\":\"Оперативный отдел (муж.) (id: 978)\",\"price\":1,\"priceType\":\"cash\",\"colors\":[]}],\"1\":[],\"2\":[],\"3\":[],\"4\":[]}]');");
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"ShopCatalog\"]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[true,true]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([[]]));");
    cursorPlayer(playerid, 57, true);
    hidePlayerHud(playerid);
    return 1;
}

stock GIBDD_ExitUniform(playerid)
{
    if(GIBDD_SelectedSkin[playerid] >= 0) SetPlayerSkinEx(playerid, GIBDD_PreviewSkin[playerid]);
    GIBDD_SelectedSkin[playerid] = -1;
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[ null ]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[false,true]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
    cursorPlayer(playerid, 0, false);
    showPlayerHud(playerid);
    return 1;
}

stock GIBDD_OpenHR(playerid)
{
    if(!GIBDD_IsMember(playerid) || !GIBDD_IsInBuilding(playerid)) return 0;
    new body[800], count[4];
    for(new d; d < 4; d++)
    {
        new query[160];
        mysql_format(mysql, query, sizeof(query), "SELECT COUNT(*) AS `cnt` FROM `gibdd_arzamas` WHERE `division`=%d", d + 1);
        new Cache:divisionCache = mysql_query(mysql, query);
        if(cache_num_rows()) cache_get_value_name_int(0, "cnt", count[d]);
        cache_delete(divisionCache);
    }
    format(body, sizeof(body), "{FFFFFF}№\t{FFFFFF}Подразделение\t{FFFFFF}Свободно мест\n[1]\tСледственный комитет\t%d\n[2]\tЭкспертно-криминалистический центр\t%d\n[3]\tОперативно-розыскная часть\t%d\n[4]\tСОБР\t%d\n{FFFF00}[5]\t{FFFF00}Как вступить в подразделение\t{FFFFFF}", GIBDD_DivisionCapacity[0]-count[0], GIBDD_DivisionCapacity[1]-count[1], GIBDD_DivisionCapacity[2]-count[2], GIBDD_DivisionCapacity[3]-count[3]);
    return SPD(playerid, 1598, DIALOG_STYLE_TABLIST_HEADERS, "{F15F2C}Кадровое агентство", body, "Выбрать", "Выход");
}

stock GIBDD_ShowDivision(playerid, division)
{
    new body[1600];
    GIBDD_SelectedDivision[playerid] = division;
    switch(division)
    {
        case 1: body = "{FFFFFF}\xd1\xee\xf2\xf0\xf3\xe4\xed\xe8\xea\xe8 \xef\xee\xe4\xf0\xe0\xe7\xe4\xe5\xeb\xe5\xed\xe8\xff \xef\xf0\xee\xe2\xee\xe4\xff\xf2 \xf1\xeb\xe5\xe4\xf1\xf2\xe2\xe5\xed\xed\xfb\xe5 \xec\xe5\xf0\xee\xef\xf0\xe8\xff\xf2\xe8\xff \xe8 \xf0\xe0\xf1\xf1\xeb\xe5\xe4\xf3\xfe\xf2 \xef\xf0\xe5\xf1\xf2\xf3\xef\xeb\xe5\xed\xe8\xff.\n\n\xd2\xe5\xe3: {FA8072}\xd1\xca{FFFFFF}\n\xd2\xf0\xe5\xe1\xee\xe2\xe0\xed\xe8\xff: {FF8C00}5 \xf0\xe0\xed\xe3 \xe8 1 \xe3\xf0\xe0\xec\xee\xf2\xe0{FFFFFF}.\n\n\xc4\xee\xf1\xf2\xf3\xef\xed\xfb\xe5 \xf0\xe0\xed\xe3\xe8: \xd1\xeb\xe5\xe4\xee\xe2\xe0\xf2\xe5\xeb\xfc-\xf1\xf2\xe0\xe6\xb8\xf0, \xec\xeb\xe0\xe4\xf8\xe8\xe9 \xf1\xeb\xe5\xe4\xee\xe2\xe0\xf2\xe5\xeb\xfc, \xf1\xeb\xe5\xe4\xee\xe2\xe0\xf2\xe5\xeb\xfc, \xf1\xf2\xe0\xf0\xf8\xe8\xe9 \xf1\xeb\xe5\xe4\xee\xe2\xe0\xf2\xe5\xeb\xfc, \xef\xee \xee\xf1\xee\xe1\xee \xe2\xe0\xe6\xed\xfb\xec \xe4\xe5\xeb\xe0\xec.\n\n\xd4\xee\xf0\xec\xe0 \xf1\xeb\xe5\xe4\xee\xe2\xe0\xf2\xe5\xeb\xff \xe4\xee\xf1\xf2\xf3\xef\xed\xe0 \xe2 \xf0\xe0\xe7\xe4\xe5\xe2\xe0\xeb\xea\xe5.\n\n\xc4\xe5\xe9\xf1\xf2\xe2\xf3\xfe\xf9\xe8\xe9 \xeb\xe8\xe4\xe5\xf0: Lisa_Toretto.\n\xcd\xe5\xee\xe1\xf5\xee\xe4\xe8\xec\xee \xef\xf0\xe5\xe4\xec\xe5\xf2\xee\xe2: 1 \xe3\xf0\xe0\xec\xee\xf2\xe0.";
        case 2: body = "{FFFFFF}\xdd\xea\xf1\xef\xe5\xf0\xf2\xed\xee-\xea\xf0\xe8\xec\xe8\xed\xe0\xeb\xe8\xf1\xf2\xfb \xef\xee\xe8\xf1\xea\xe0 \xf3\xeb\xe8\xea \xe8 \xef\xf0\xee\xe2\xee\xe4\xff\xf2 \xea\xf0\xe8\xec\xe8\xed\xe0\xeb\xe8\xf1\xf2\xe8\xf7\xe5\xf1\xea\xe8\xe5 \xfd\xea\xf1\xef\xe5\xf0\xf2\xe8\xe7\xfb.\n\n\xd2\xe5\xe3: {FA8072}\xdd\xca\xd6{FFFFFF}\n\xd2\xf0\xe5\xe1\xee\xe2\xe0\xed\xe8\xff: {FF8C00}2 \xf0\xe0\xed\xe3 \xe8 1 \xe3\xf0\xe0\xec\xee\xf2\xe0{FFFFFF}.\n\n\xd4\xee\xf0\xec\xe0 \xea\xf0\xe8\xec\xe8\xed\xe0\xeb\xe8\xf1\xf2\xe0 \xe4\xee\xf1\xf2\xf3\xef\xed\xe0 \xe2 \xf0\xe0\xe7\xe4\xe5\xe2\xe0\xeb\xea\xe5.\n\n\xcb\xe8\xe4\xe5\xf0 \xed\xe5 \xed\xe0\xe7\xed\xe0\xf7\xe5\xed.";
        case 3: body = "{FFFFFF}\xce\xef\xe5\xf0\xe0\xf2\xe8\xe2\xed\xe8\xea\xe8 \xe7\xe0\xed\xe8\xec\xe0\xfe\xf2\xf1\xff \xf0\xfb\xf1\xea\xee\xec \xef\xee\xe4\xee\xe7\xf0\xe5\xe2\xe0\xe5\xec\xfb\xf5, \xf1\xef\xe5\xf6\xee\xef\xe5\xf0\xe0\xf6\xe8\xff\xec\xe8 \xe8 \xe7\xe0\xe4\xe5\xf0\xe6\xe0\xed\xe8\xff\xec\xe8.\n\n\xd2\xe5\xe3: {FA8072}\xce\xd0\xd7{FFFFFF}\n\xd2\xf0\xe5\xe1\xee\xe2\xe0\xed\xe8\xff: {FF8C00}1 \xf0\xe0\xed\xe3 \xe8 2 \xe3\xf0\xe0\xec\xee\xf2\xfb{FFFFFF}.\n\n\xd4\xee\xf0\xec\xe0 \xee\xef\xe5\xf0\xe0\xf2\xe8\xe2\xed\xe8\xea\xe0 \xe4\xee\xf1\xf2\xf3\xef\xed\xe0 \xe2 \xf0\xe0\xe7\xe4\xe5\xe2\xe0\xeb\xea\xe5.\n\n\xcb\xe8\xe4\xe5\xf0 \xed\xe5 \xed\xe0\xe7\xed\xe0\xf7\xe5\xed.";
        default: body = "{FFFFFF}\xd1\xce\xc1\xd0 \xea\xee\xed\xf2\xf0\xee\xeb\xe8\xf0\xf3\xe5\xf2 \xe7\xee\xed\xfb \xe2\xeb\xe8\xff\xed\xe8\xff, \xe7\xe0\xf5\xe2\xe0\xf2\xfb\xe2\xe0\xe5\xf2 \xe8 \xe7\xe0\xf9\xe8\xf9\xe0\xe5\xf2 \xf2\xe5\xf0\xf0\xe8\xf2\xee\xf0\xe8\xe8, \xe2\xfb\xef\xee\xeb\xed\xff\xe5\xf2 \xf1\xef\xe5\xf6\xe7\xe0\xe4\xe0\xed\xe8\xff.\n\n\xd2\xe5\xe3: {FA8072}\xd1\xce\xc1\xd0{FFFFFF}\n\xd2\xf0\xe5\xe1\xee\xe2\xe0\xed\xe8\xff: {FF8C00}5 \xf0\xe0\xed\xe3 \xe8 1 \xe3\xf0\xe0\xec\xee\xf2\xe0{FFFFFF}.\n\n\xd4\xee\xf0\xec\xe0 \xe1\xee\xe9\xf6\xe0 \xd1\xce\xc1\xd0 \xe4\xee\xf1\xf2\xf3\xef\xed\xe0 \xe2 \xf0\xe0\xe7\xe4\xe5\xe2\xe0\xeb\xea\xe5.\n\n\xcb\xe8\xe4\xe5\xf0 \xed\xe5 \xed\xe0\xe7\xed\xe0\xf7\xe5\xed.";
    }
    return SPD(playerid, 1599, DIALOG_STYLE_MSGBOX, "{F15F2C}\xcf\xee\xe4\xf0\xe0\xe7\xe4\xe5\xeb\xe5\xed\xe8\xe5", body, "\xc2\xf1\xf2\xf3\xef\xe8\xf2\xfc", "\xcd\xe0\xe7\xe0\xe4");
}

stock GIBDD_JoinDivision(playerid, division)
{
    new minRank, needGramota;
    switch(division)
    {
        case 1: minRank = 5, needGramota = 1;
        case 2: minRank = 2, needGramota = 1;
        case 3: minRank = 1, needGramota = 2;
        case 4: minRank = 5, needGramota = 1;
        default: return 0;
    }
    if(GIBDD_Division[playerid] > 0) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xc2\xfb \xf3\xe6\xe5 \xf1\xee\xf1\xf2\xee\xe8\xf2\xe5 \xe2 \xef\xee\xe4\xf0\xe0\xe7\xe4\xe5\xeb\xe5\xed\xe8\xe8", 2500);
    if(PI[playerid][pRank] < minRank) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xcd\xe5\xe4\xee\xf1\xf2\xe0\xf2\xee\xf7\xed\xfb\xe9 \xf0\xe0\xed\xe3 \xe2\xee \xf4\xf0\xe0\xea\xf6\xe8\xe8", 2500);
    if(GetCount(playerid, 7959) < needGramota) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xcd\xe5\xee\xe1\xf5\xee\xe4\xe8\xec\xee \xe8\xec\xe5\xf2\xfc \xe2 \xe8\xed\xe2\xe5\xed\xf2\xe0\xf0\xe5 \xe3\xf0\xe0\xec\xee\xf2\xfb", 2500);
    new query[160];
    mysql_format(mysql, query, sizeof(query), "SELECT COUNT(*) AS `cnt` FROM `gibdd_arzamas` WHERE `division`=%d", division);
    new Cache:divisionCache = mysql_query(mysql, query), occupied;
    if(cache_num_rows()) cache_get_value_name_int(0, "cnt", occupied);
    cache_delete(divisionCache);
    if(occupied >= GIBDD_DivisionCapacity[division - 1]) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xc2 \xef\xee\xe4\xf0\xe0\xe7\xe4\xe5\xeb\xe5\xed\xe8\xe8 \xed\xe5\xf2 \xf1\xe2\xee\xe1\xee\xe4\xed\xfb\xf5 \xec\xe5\xf1\xf2", 2500);
    DeleteItem(playerid, 7959, needGramota);
    GIBDD_Division[playerid] = division;
    GIBDD_SaveData(playerid);
    return GIBDD_Notify(playerid, "succeeded", "\xd3\xf1\xef\xe5\xf8\xed\xee", "\xc2\xfb \xef\xf0\xe8\xed\xff\xf2\xfb \xe2 \xef\xee\xe4\xf0\xe0\xe7\xe4\xe5\xeb\xe5\xed\xe8\xe5", 3500);
}

stock GIBDD_OpenStorage(playerid)
{
    if(!GIBDD_IsMember(playerid) || !GIBDD_IsInBuilding(playerid) || !TeamDuty{playerid}) return 0;
    GIBDD_StorageOpen[playerid] = true;
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
    executeEvent(playerid, 0, "window.executeEvent('event.inventory.playerInventory', '[{\"action\":0,\"data\":{\"type\":11,\"items\":[{\"slot\":5,\"available\":1,\"item\":4192,\"amount\":1,\"text\":\"\",\"time\":0}],\"max_slot\":210}}]');");
    executeEvent(playerid, 0, "window.executeEvent('event.inventory.playerInventory', '[{\"action\":1,\"data\":{\"name\":\"\",\"type\":0}}]');");
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"Inventory\"]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[true,true]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([[]]));");
    executeEvent(playerid, 0, "window.executeEvent('event.inventory.setStoreVisible', '[true, 11]');");
    cursorPlayer(playerid, 62, true);
    hidePlayerHud(playerid);
    return 1;
}

stock GIBDD_ShowStorageOptions(playerid)
{
    if(!GIBDD_IsMember(playerid) || !GIBDD_IsInBuilding(playerid) || !TeamDuty{playerid}) return 0;
    return SPD(playerid, 723, DIALOG_STYLE_LIST, "{F15F2C}Склад городской полиции", "- Взять табельное оружие\n- Взять дубинку и бронежилет\n- Взять щит [5 ранг]\n- Взять одежду и набор [6 ранг]\n- Зоны влияния", "Выбрать", "Закрыть");
}

stock GIBDD_StoreMakarov(playerid, amount)
{
    if(!GIBDD_IsMember(playerid) || !TeamDuty{playerid} || amount < 1 || amount > 100) return 0;
    if(OrgInfo[TEAM_ARSPOLICE][oMats] < amount * 50) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xcd\xe5\xe4\xee\xf1\xf2\xe0\xf2\xee\xf7\xed\xee \xec\xe0\xf2\xe5\xf0\xe8\xe0\xeb\xee\xe2 \xed\xe0 \xf1\xea\xeb\xe0\xe4\xe5", 2200);
    if(!AddItem(playerid, 4192, amount)) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xcd\xe5\xf2 \xec\xe5\xf1\xf2\xe0 \xe2 \xe8\xed\xe2\xe5\xed\xf2\xe0\xf0\xe5", 2200);
    OrgInfo[TEAM_ARSPOLICE][oMats] -= amount * 50;
    SaveOrg(TEAM_ARSPOLICE);
    SaveInventory(playerid);
    f(global_str, 180, "%s \xe2\xe7\xff\xeb \xe8\xe7 \xf5\xf0\xe0\xed\xe8\xeb\xe8\xf9\xe0 Makarov Standart (%d \xf8\xf2.) \xe7\xe0 %d \xec\xe0\xf2\xe5\xf0\xe8\xe0\xeb\xee\xe2, \xee\xf1\xf2\xe0\xeb\xee\xf1\xfc \xe2 \xf5\xf0\xe0\xed\xe8\xeb\xe8\xf9\xe5: %d", PN(playerid), amount, amount * 50, OrgInfo[TEAM_ARSPOLICE][oMats]);
    ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
    return GIBDD_Notify(playerid, "succeeded", "\xd3\xf1\xef\xe5\xf8\xed\xee", "\xcf\xe8\xf1\xf2\xee\xeb\xe5\xf2 \xe2\xfb\xe4\xe0\xed \xe2 \xe8\xed\xe2\xe5\xed\xf2\xe0\xf0\xfc", 2500);
}

stock GIBDD_TakeEquipment(playerid, listitem)
{
    if(!GIBDD_IsMember(playerid) || !TeamDuty{playerid} || !GIBDD_IsInBuilding(playerid)) return 0;
    switch(listitem)
    {
        case 0: return GIBDD_OpenStorage(playerid);
        case 1:
        {
            GivePlayerWeapon(playerid, 3, 1);
            UpdatePlayerArmour(playerid, 100.0);
            f(global_str, 150, "%s \xe1\xe5\xf0\xb8\xf2 \xf2\xe0\xe1\xe5\xeb\xfc\xed\xee\xe5 \xee\xf0\xf3\xe6\xe8\xe5", PN(playerid));
            ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
            return 1;
        }
        case 2:
        {
            if(PI[playerid][pRank] < 5) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xc4\xee\xf1\xf2\xf3\xef\xed\xee \xf1 5 \xf0\xe0\xed\xe3\xe0", 1800);
            PI[playerid][pShield] = 100.0;
            return GIBDD_Notify(playerid, "succeeded", "\xd3\xf1\xef\xe5\xf8\xed\xee", "\xd9\xe8\xf2 \xe2\xfb\xe4\xe0\xed", 2200);
        }
        case 3:
        {
            if(PI[playerid][pRank] < 6) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xc4\xee\xf1\xf2\xf3\xef\xed\xee \xf1 6 \xf0\xe0\xed\xe3\xe0", 1800);
            GivePlayerWeapon(playerid, 24, 50);
            GivePlayerWeapon(playerid, 3, 1);
            UpdatePlayerArmour(playerid, 100.0);
            f(global_str, 160, "%s \xe1\xe5\xf0\xe5\xf2 \xf1\xef\xe5\xf6\xe8\xe0\xeb\xfc\xed\xfb\xe9 \xf1\xeb\xf3\xe6\xe5\xe1\xed\xfb\xe9 \xea\xee\xec\xef\xeb\xe5\xea\xf2", PN(playerid));
            ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
            return GIBDD_OpenUniform(playerid);
        }
        case 4: return GIBDD_InfluenceZone(playerid);
    }
    return 0;
}

stock GIBDD_InfluenceZone(playerid)
{
    if(!GIBDD_IsMember(playerid) || !TeamDuty{playerid}) return 0;
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
    executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[\"InfluenceZone\"]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[true,true]');");
    executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([[]]));");
    executeEvent(playerid, 0, (str_f("window.executeEvent('event.influenceZone.initializePlayerInfo', '[{\"fraction\":\"\xc3\xc8\xc1\xc4\xc4 \xc0\xf0\xe7\xe0\xec\xe0\xf1\",\"score\":%d,\"coins\":0}]');", GIBDD_Merit[playerid])));
    cursorPlayer(playerid, 148, true);
    hidePlayerHud(playerid);
    return 1;
}

stock GIBDD_ShowCalls(playerid)
{
    if(!GIBDD_IsMember(playerid) || !TeamDuty{playerid}) return 0;
    return SPD(playerid, 0, DIALOG_STYLE_MSGBOX, "{F15F2C}Список вызовов", "На данный момент нет вызовов", "Закрыть", "");
}

stock GIBDD_ShowWanted(playerid)
{
    new body[2400], row[128], count;
    body = "{FFFFFF}\xcd\xe8\xea (ID)\t\xd3\xf0\xee\xe2\xe5\xed\xfc \xf0\xee\xe7\xfb\xf1\xea\xe0\t\xd0\xe0\xf1\xf1\xf2\xee\xff\xed\xe8\xe5\n";
    GIBDD_WantedCount[playerid] = 0;
    foreach(new i: Player)
    {
        if(!pTemp[i][tAuthorized] || PI[i][pWanted] <= 0 || i == playerid) continue;
        new Float:x, Float:y, Float:z;
        GetPlayerPos(i, x, y, z);
        new distance = floatround(GetPlayerDistanceFromPoint(playerid, x, y, z));
        format(row, sizeof(row), "%s[%d]\t%d\t%d \xec\n", PN(i), i, PI[i][pWanted], distance);
        strcat(body, row, sizeof(body));
        GIBDD_WantedTarget[playerid][GIBDD_WantedCount[playerid]++] = i;
        count++;
        if(count >= MAX_PLAYERS) break;
    }
    if(!count) return SPD(playerid, 1606, DIALOG_STYLE_MSGBOX, "{F15F2C}\xd0\xe0\xe7\xfb\xf1\xea\xe8\xe2\xe0\xe5\xec\xfb\xe5 \xee\xed\xeb\xe0\xe9\xed", "\xcd\xe5\xf2 \xe8\xe3\xf0\xee\xea\xee\xe2 \xe2 \xf0\xee\xe7\xfb\xf1\xea\xe5", "\xc7\xe0\xea\xf0\xfb\xf2\xfc", "");
    return SPD(playerid, 1606, DIALOG_STYLE_TABLIST_HEADERS, "{F15F2C}\xd0\xe0\xe7\xfb\xf1\xea\xe8\xe2\xe0\xe5\xec\xfb\xe5 \xee\xed\xeb\xe0\xe9\xed", body, "\xc2\xfb\xe1\xf0\xe0\xf2\xfc", "\xc7\xe0\xea\xf0\xfb\xf2\xfc");
}

stock GIBDD_RadialMain(playerid)
{
    if(!GIBDD_IsMember(playerid)) return 0;
    executeEvent(playerid, 0, "window.executeEvent('event.radialMenu.items.push', '[[{\"id\":5,\"title\":\"\xcc\xee\xff \xee\xf0\xe3\xe0\xed\xe8\xe7\xe0\xf6\xe8\xff\",\"icon\":\"organization_type\",\"actions\":[{\"id\":50,\"subid\":-1,\"title\":\"\xd1\xef\xe8\xf1\xee\xea \xe2\xfb\xe7\xee\xe2\xee\xe2\",\"icon\":\"call_list\"},{\"id\":84,\"subid\":-1,\"title\":\"\xd3\xe4\xee\xf1\xf2\xee\xe2\xe5\xf0\xe5\xed\xe8\xe5\",\"icon\":\"badge\"},{\"id\":123,\"subid\":-1,\"title\":\"\xd1\xef\xe8\xf1\xee\xea \xf0\xe0\xe7\xfb\xf1\xea\xe8\xe2\xe0\xe5\xec\xfb\xf5\",\"icon\":\"wanted\"},{\"id\":53,\"subid\":-1,\"title\":\"\xcf\xee\xf1\xf2\xe0\xe2\xe8\xf2\xfc \xee\xe3\xf0\xe0\xe6\xe4\xe5\xed\xe8\xe5\",\"icon\":\"fence\"},{\"id\":51,\"subid\":-1,\"title\":\"\xc4\xee\xf1\xf2\xe0\xf2\xfc \xe6\xe5\xe7\xeb\",\"icon\":\"get_rod\"},{\"id\":124,\"subid\":-1,\"title\":\"\xc7\xee\xed\xfb \xe2\xeb\xe8\xff\xed\xe8\xff\",\"icon\":\"zone\"},{\"id\":125,\"subid\":-1,\"title\":\"\xcd\xe0\xe9\xf2\xe8 \xe8\xe3\xf0\xee\xea\xe0\",\"icon\":\"find\"},{\"id\":126,\"subid\":-1,\"title\":\"\xc7\xe0\xea\xf0\xfb\xf2\xfc\xf1\xff \xf9\xe8\xf2\xee\xec\",\"icon\":\"sh\"}]}]]');");
    return 1;
}

stock GIBDD_RadialTarget(playerid, targetid)
{
    if(!GIBDD_IsMember(playerid)) return 0;
    executeEvent(playerid, 0, "window.executeEvent('event.radialMenu.items.push', '[[{\"id\":5,\"title\":\"\xce\xf0\xe3\xe0\xed\xe8\xe7\xe0\xf6\xe8\xff\",\"icon\":\"organization_type\",\"actions\":[{\"id\":85,\"subid\":-1,\"title\":\"\xcf\xee\xea\xe0\xe7\xe0\xf2\xfc \xf3\xe4\xee\xf1\xf2\xee\xe2\xe5\xf0\xe5\xed\xe8\xe5\",\"icon\":\"badge\"},{\"id\":128,\"subid\":-1,\"title\":\"\xcd\xe0\xe4\xe5\xf2\xfc \xed\xe0\xf0\xf3\xf7\xed\xe8\xea\xe8\",\"icon\":\"cuff\"},{\"id\":54,\"subid\":-1,\"title\":\"\xcf\xee\xec\xe5\xf2\xe8\xf2\xfc \xe8\xe3\xf0\xee\xea\xe0\",\"icon\":\"mark_player\"},{\"id\":86,\"subid\":-1,\"title\":\"\xce\xe1\xfb\xf1\xea\xe0\xf2\xfc \xe8\xe3\xf0\xee\xea\xe0\",\"icon\":\"frisk\"},{\"id\":130,\"subid\":-1,\"title\":\"\xc2\xfb\xe4\xe0\xf2\xfc \xf0\xee\xe7\xfb\xf1\xea\",\"icon\":\"su\"},{\"id\":132,\"subid\":-1,\"title\":\"\xcf\xee\xf1\xe0\xe4\xe8\xf2\xfc \xe2 \xf2/\xf1\",\"icon\":\"incar\"},{\"id\":133,\"subid\":-1,\"title\":\"\xce\xf8\xf2\xf0\xe0\xf4\xee\xe2\xe0\xf2\xfc\",\"icon\":\"ticket\"},{\"id\":134,\"subid\":-1,\"title\":\"\xc0\xf0\xe5\xf1\xf2\xee\xe2\xe0\xf2\xfc\",\"icon\":\"arrest\"},{\"id\":135,\"subid\":-1,\"title\":\"\xcf\xee\xf1\xec\xee\xf2\xf0\xe5\xf2\xfc \xe4\xee\xea\xf3\xec\xe5\xed\xf2\xfb\",\"icon\":\"getpass\"},{\"id\":137,\"subid\":-1,\"title\":\"\xd1\xee\xf0\xe2\xe0\xf2\xfc \xec\xe0\xf1\xea\xf3\",\"icon\":\"unmask\"}]}]]');");
    return 1;
}

stock GIBDD_HandleRadialAction(playerid, actionid, subid)
{
    if(!GIBDD_IsMember(playerid) || !TeamDuty{playerid}) return 0;
    new targetid = RadialTargetID[playerid];
    if(actionid == 50) return Radial_Close(playerid), GIBDD_ShowCalls(playerid);
    if(actionid == 84) return Radial_Close(playerid), callcmd::showbadge(playerid, IntToStr(playerid));
    if(actionid == 123) return Radial_Close(playerid), GIBDD_ShowWanted(playerid);
    if(actionid == 53) return Radial_Close(playerid), callcmd::putobject(playerid, "");
    if(actionid == 51)
    {
        Radial_Close(playerid);
        if(!IsPlayerAttachedSlotUsedEx(playerid, 0)) SetPlayerAttachedObject(playerid, 0, 323, 6, 0.0130, 0.0330, 0.0460, 0.0000, 19.2000, 0.0000, 1.0000, 1.0000, 1.0000, 0, 0);
        f(global_str, 128, "%s \xe4\xee\xf1\xf2\xe0\xeb \xef\xee\xeb\xe8\xf6\xe5\xe9\xf1\xea\xe8\xe9 \xe6\xe5\xe7\xeb", PN(playerid));
        ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
        return SCM(playerid, COLOR_VALIK, "[\xc8\xed\xf4\xee\xf0\xec\xe0\xf6\xe8\xff] {FFFFFF}\xd7\xf2\xee\xe1\xfb \xe8\xf1\xef\xee\xeb\xfc\xe7\xee\xe2\xe0\xf2\xfc, \xef\xee\xe2\xe5\xf0\xed\xe8\xf2\xe5\xf1\xfc \xe2 \xf1\xf2\xee\xf0\xee\xed\xf3 \xf2/\xf1 \xe8 \xed\xe0\xe6\xec\xe8\xf2\xe5 \xef\xf0\xe0\xe2\xf3\xfe \xea\xed\xee\xef\xea\xf3.");
    }
    if(actionid == 124) return Radial_Close(playerid), GIBDD_InfluenceZone(playerid);
    if(actionid == 125)
    {
        Radial_Close(playerid);
        GIBDD_InputMode[playerid] = 1;
        return SPD(playerid, 1219, DIALOG_STYLE_INPUT, "{F15F2C}{2ECCFA}\xcf\xd0\xc8\xcc\xc5\xcd\xc5\xcd\xc8\xc5 | {FFFFFF}\xcd\xc0\xc9\xd2\xc8 \xc8\xc3\xd0\xce\xca\xc0", "{FFFFFF}\n\xd3\xea\xe0\xe6\xe8\xf2\xe5 ID \xe8\xe3\xf0\xee\xea\xe0, \xea\xee\xf2\xee\xf0\xee\xe3\xee \xed\xe5\xee\xe1\xf5\xee\xe4\xe8\xec\xee \xed\xe0\xe9\xf2\xe8.\n", "\xc4\xe0\xeb\xe5\xe5", "\xc2\xfb\xf5\xee\xe4");
    }
    if(actionid == 126)
    {
        Radial_Close(playerid);
        if(PI[playerid][pRank] < 5) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xc4\xee\xf1\xf2\xf3\xef\xed\xee \xf1 5 \xf0\xe0\xed\xe3\xe0", 1800);
        if(PI[playerid][pShield] <= 0.0) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xd1\xed\xe0\xf7\xe0\xeb\xe0 \xef\xee\xeb\xf3\xf7\xe8\xf2\xe5 \xf9\xe8\xf2 \xed\xe0 \xf1\xea\xeb\xe0\xe4\xe5", 1800);
        if(!UsingShield{playerid})
        {
            ResetShield[playerid] = 20;
            UsingShield{playerid} = true;
            if(!IsPlayerAttachedSlotUsedEx(playerid, 7)) SetPlayerAttachedObject(playerid, 7, 18637, 14, 0.0, 0.0, 0.0, 0.0, 180.0, 180.0);
            ApplyAnimationEx(playerid, "PED", "WEAPON_CROUCH", 4.1, 0, 1, 1, 1, 0, 0);
        }
        else
        {
            if(!IsPlayerAttachedSlotUsedEx(playerid, 7)) SetPlayerAttachedObject(playerid, 7, 18637, 1, 0.15, -0.05, 0.18, 90, 0, 270);
            UsingShield{playerid} = false;
            ClearAnimationsEx(playerid);
        }
        return 1;
    }
    if(actionid == 85 || actionid == 128 || actionid == 54 || actionid == 86 || actionid == 130 || actionid == 132 || actionid == 133 || actionid == 134 || actionid == 135 || actionid == 137)
    {
        Radial_Close(playerid);
        if(!IsPlayerConnected(targetid) || targetid == playerid || !ProxDetectorS(5.0, playerid, targetid)) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xc8\xe3\xf0\xee\xea \xed\xe5\xe4\xee\xf1\xf2\xf3\xef\xe5\xed \xe8\xeb\xe8 \xf1\xeb\xe8\xf8\xea\xee\xec \xe4\xe0\xeb\xe5\xea\xee", 2000);
        switch(actionid)
        {
            case 85: return callcmd::showbadge(playerid, IntToStr(targetid));
            case 128: return callcmd::cuff(playerid, IntToStr(targetid));
            case 54: return callcmd::z(playerid, IntToStr(targetid));
            case 86: return callcmd::frisk(playerid, IntToStr(targetid));
            case 130:
            {
                GIBDD_TicketOfficer[playerid] = targetid;
                GIBDD_InputMode[playerid] = 2;
                return SPD(playerid, 1219, DIALOG_STYLE_INPUT, "{F15F2C}{2ECCFA}\xcf\xd0\xc8\xcc\xc5\xcd\xc5\xcd\xc8\xc5 | {FFFFFF}\xc2\xdbl\xc4\xc0\xd2\xdc \xd0\xce\xc7\xdb\xd1\xca", "{FFFFFF}\n\xd3\xea\xe0\xe6\xe8\xf2\xe5 \xea\xee\xeb\xe8\xf7\xe5\xf1\xf2\xe2\xee \xe7\xe2\xe5\xe7\xe4 \xe8 \xef\xf0\xe8\xf7\xe8\xed\xf3.\n\xd4\xee\xf0\xec\xe0\xf2: 2, \xcd\xe0\xf0\xf3\xf8\xe5\xed\xe8\xe5 \xcf\xc4\xc4", "\xc4\xe0\xeb\xe5\xe5", "\xc2\xfb\xf5\xee\xe4");
            }
            case 132: return callcmd::incar(playerid, (str_f("%d 1", targetid)));
            case 133:
            {
                GIBDD_TicketOfficer[playerid] = targetid;
                GIBDD_InputMode[playerid] = 3;
                return SPD(playerid, 1219, DIALOG_STYLE_INPUT, "{F15F2C}{2ECCFA}\xcf\xd0\xc8\xcc\xc5\xcd\xc5\xcd\xc8\xc5 | {FFFFFF}\xce\xd8\xd2\xd0\xc0\xd4\xce\xc2\xc0\xd2\xdc", "{FFFFFF}\n\xd3\xea\xe0\xe6\xe8\xf2\xe5 \xf7\xe5\xf0\xe5\xe7 \xe7\xe0\xef\xff\xf2\xf3: \xf1\xf3\xec\xec\xe0, \xee\xf7\xea\xe8 \xea\xf0\xe8\xec\xe8\xed\xe0\xeb\xfc\xed\xee\xe9 \xe0\xea\xf2\xe8\xe2\xed\xee\xf1\xf2\xe8 (0-100), \xef\xf0\xe8\xf7\xe8\xed\xe0.\n\xcd\xe0\xef\xf0\xe8\xec\xe5\xf0: 1000, 0, \xcd\xe0\xf0\xf3\xf8\xe5\xed\xe8\xe5 \xcf\xc4\xc4", "\xc4\xe0\xeb\xe5\xe5", "\xc2\xfb\xf5\xee\xe4");
            }
            case 134: return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xd1\xe8\xf1\xf2\xe5\xec\xe0 \xe0\xf0\xe5\xf1\xf2\xe0 \xe2 \xf1\xe5\xf0\xe2\xe5\xf0\xed\xee\xec \xea\xee\xe4\xe5 \xed\xe5 \xef\xee\xe4\xea\xeb\xfe\xf7\xe5\xed\xe0; \xe8\xf1\xef\xee\xeb\xfc\xe7\xf3\xe9\xf2\xe5 \xf1\xe2\xff\xe7\xea\xf3 \xe8 \xe4\xe5\xec\xee\xf0\xe3\xe0\xed \xf2\xee\xeb\xfc\xea\xee \xef\xee \xef\xf0\xe0\xe2\xe8\xeb\xe0\xec \xe0\xe4\xec\xe8\xed\xe8\xf1\xf2\xf0\xe0\xf2\xe8\xe2\xed\xee\xe3\xee \xed\xe0\xea\xe0\xe7\xe0", 3000);
            case 135: return callcmd::showpass(playerid, IntToStr(targetid));
            case 137:
            {
                if(PI[targetid][pMaskON] <= 0) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xd3 \xe8\xe3\xf0\xee\xea\xe0 \xed\xe5\xf2 \xec\xe0\xf1\xea\xe8", 1800);
                PI[targetid][pMaskON] = 0;
                if(TeamDuty{targetid}) SetPlayerColor(targetid, TeamColors[GetTeamID(targetid)][0]);
                else SetPlayerColor(targetid, 0xFFFFFF80);
                f(global_str, 128, "%s \xf1\xee\xf0\xe2\xe0\xeb \xec\xe0\xf1\xea\xf3 \xf1 %s", PN(playerid), PN(targetid));
                ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
                return 1;
            }
        }
    }
    return 0;
}

stock GIBDD_HandleCef(playerid, const text[])
{
    new event[64], value;
    if(!GIBDD_IsMember(playerid)) return 0;
    if(sscanf(text, "P<|>s[64]i", event, value)) value = -1;
    if(!strcmp(event, "shop.selectitem", true))
    {
        if(!TeamDuty{playerid}) return 1;
        for(new i; i < sizeof(GIBDD_UniformIds); i++)
        {
            if(GIBDD_UniformIds[i] != value) continue;
            if(value >= 452) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xdd\xf2\xe0 \xf4\xee\xf0\xec\xe0 \xe2\xe0\xec \xed\xe5\xe4\xee\xf1\xf2\xf3\xef\xed\xe0", 2400);
            GIBDD_SelectedSkin[playerid] = GIBDD_UniformSkins[i];
            SetPlayerSkinEx(playerid, GIBDD_SelectedSkin[playerid]);
            return 1;
        }
        return 0;
    }
    if(!strcmp(text, "shop.order.reset", true)) return GIBDD_ExitUniform(playerid);
    if(!strcmp(text, "shop.order.complete", true))
    {
        if(GIBDD_SelectedSkin[playerid] < 0) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xd1\xed\xe0\xf7\xe0\xeb\xe0 \xe2\xfb\xe1\xe5\xf0\xe8\xf2\xe5 \xf4\xee\xf0\xec\xf3", 2000);
        GIBDD_WorkSkin[playerid] = GIBDD_SelectedSkin[playerid];
        SetPlayerSkinEx(playerid, GIBDD_WorkSkin[playerid]);
        GIBDD_SaveData(playerid);
        GIBDD_SelectedSkin[playerid] = -1;
        executeEvent(playerid, 0, "window.executeEvent('event.setActiveView', '[ null ]');");
        executeEvent(playerid, 0, "window.executeEvent('cef.toggleServerCursor', '[false,true]');");
        executeEvent(playerid, 0, "window.executeEvent('cef.hud.updateVisibleComponents', JSON.stringify([['walletMoney','needsInformation','serverInformation','wanted','weaponInformation','voiceChatSpeakers','questsInformation','radio','levelInformation','speedometer','banner','playerVipDuration',]]));");
        cursorPlayer(playerid, 0, false);
        showPlayerHud(playerid);
        SPD(playerid, 0, DIALOG_STYLE_MSGBOX, "{F15F2C}", "\xc2\xfb \xf3\xf1\xef\xe5\xf8\xed\xee \xee\xf4\xee\xf0\xec\xe8\xeb\xe8 \xf1\xe2\xee\xfe \xf0\xe0\xe1\xee\xf7\xf3\xfe \xf4\xee\xf0\xec\xf3.\n\n\xc2\xe0\xf8\xe0 \xee\xe4\xe5\xe6\xe4\xe0 \xf1\xee\xf5\xf0\xe0\xed\xe5\xed\xe0.", "\xc7\xe0\xea\xf0\xfb\xf2\xfc", "");
        return 1;
    }
    if(!strcmp(text, "influenceZone.ready", true))
    {
        executeEvent(playerid, 0, (str_f("window.executeEvent('event.influenceZone.initializePlayerInfo', '[{\"fraction\":\"\xc3\xc8\xc1\xc4\xc4 \xc0\xf0\xe7\xe0\xec\xe0\xf1\",\"score\":%d,\"coins\":0}]');", GIBDD_Merit[playerid])));
        return 1;
    }
    if(strfind(text, "clickOnBlock|", true) == 0 && strfind(text, "\"type\":11", true) != -1 && (strfind(text, "\"slot\":5", true) != -1 || strfind(text, "\"slot\": 5", true) != -1))
    {
        if(!GIBDD_StorageOpen[playerid]) return 1;
        GIBDD_InputMode[playerid] = 4;
        return SPD(playerid, 12, DIALOG_STYLE_INPUT, "{F15F2C}", "{FFFFFF}\xcd\xe0\xe8\xec\xe5\xed\xee\xe2\xe0\xed\xe8\xe5: {FDCF28}Makarov Standart{FFFFFF}\n\n\xd1\xf2\xee\xe8\xec\xee\xf1\xf2\xfc: {97FC9A}50 \xec\xe0\xf2\xe5\xf0\xe8\xe0\xeb\xee\xe2{FFFFFF}\n\xc2\xe2\xe5\xe4\xe8\xf2\xe5 \xe6\xe5\xeb\xe0\xe5\xec\xee\xe5 \xea\xee\xeb\xe8\xf7\xe5\xf1\xf2\xe2\xee:", "\xca\xf3\xef\xe8\xf2\xfc", "\xc7\xe0\xea\xf0\xfb\xf2\xfc");
    }
    if(!strcmp(text, "onActiveViewChanged|null", true) && GIBDD_StorageOpen[playerid])
    {
        GIBDD_StorageOpen[playerid] = false;
        showPlayerHud(playerid);
        return 0;
    }
    return 0;
}

stock GIBDD_HandleDialog(playerid, dialogid, response, listitem, const inputtext[])
{
    if(dialogid == 722)
    {
        if(!response) return 1;
        if(!GIBDD_IsMember(playerid)) return 1;
        if(!TeamDuty{playerid})
        {
            if(listitem == 0)
            {
                TeamDuty{playerid} = true;
                SetPlayerColor(playerid, TeamColors[TEAM_ARSPOLICE][0]);
                SetPlayerSkinEx(playerid, GetSkinOfPlayer(playerid));
                TogglePlayerControllable(playerid, true);
                GIBDD_OriginalSkin[playerid] = PI[playerid][pSkin][0];
                f(global_str, 160, "%s \xef\xe5\xf0\xe5\xee\xe4\xe5\xe2\xe0\xe5\xf2\xf1\xff \xe2 \xf0\xe0\xe1\xee\xf7\xf3\xfe \xee\xe4\xe5\xe6\xe4\xf3.", PN(playerid));
                ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
                SCM(playerid, COLOR_ORANGE, "[\xc4\xee\xe1\xeb\xe5\xf1\xf2\xfc] \xd1\xe5\xe9\xf7\xe0\xf1 \xf3 \xe2\xe0\xf1 0/100 \xee\xf7\xea\xee\xe2 \xe4\xee\xe1\xeb\xe5\xf1\xf2\xe8, \xea\xee\xeb\xe8\xf7\xe5\xf1\xf2\xe2\xee \xe7\xe0\xef\xee\xeb\xed\xe5\xed\xe8\xe9 \xef\xee\xe4\xf0\xff\xe4: 0");
                SCM(playerid, COLOR_ORANGE, "[\xc4\xee\xe1\xeb\xe5\xf1\xf2\xfc] \xc7\xe0 \xef\xee\xf1\xeb\xe5\xe4\xed\xe8\xe5 \xf1\xf3\xf2\xea\xe8 \xe2\xfb \xe7\xe0\xf0\xe0\xe1\xee\xf2\xe0\xeb\xe8 0 \xee\xf7\xea\xee\xe2, \xe1\xfb\xeb\xee \xe0\xe2\xf2\xee\xec\xe0\xf2\xe8\xf7\xe5\xf1\xea\xe8 \xf1\xef\xe8\xf1\xe0\xed\xee 0 \xee\xf7\xea\xee\xe2.");
                return 1;
            }
            if(listitem == 1) return GIBDD_ShowMerit(playerid);
        }
        else
        {
            if(listitem == 0)
            {
                TeamDuty{playerid} = false;
                SetPlayerSkinEx(playerid, PI[playerid][pSkin][0]);
                TogglePlayerControllable(playerid, true);
                SetPlayerColor(playerid, 0xFDFCFC15);
                if(IsACop(playerid))
                {
                    UpdatePlayerArmour(playerid, 0.0);
                    PI[playerid][pShield] = 0.0;
                    if(UsingShield{playerid}) RemovePlayerAttachedObject(playerid, 7);
                    UsingShield{playerid} = false;
                    _ResetGun(playerid);
                }
                f(global_str, 160, "%s \xef\xe5\xf0\xe5\xee\xe4\xe5\xe2\xe0\xe5\xf2\xf1\xff \xe2 \xf1\xe2\xee\xfe \xee\xe4\xe5\xe6\xe4\xf3.", PN(playerid));
                ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
                return 1;
            }
            if(listitem == 1) return GIBDD_OpenUniform(playerid);
            if(listitem == 2) return GIBDD_ShowMerit(playerid);
        }
        return 1;
    }
    if(dialogid == 1598)
    {
        if(!response) return 1;
        if(listitem == 4) return SPD(playerid, 1755, DIALOG_STYLE_MSGBOX, "{F15F2C}\xca\xe0\xea \xe2\xf1\xf2\xf3\xef\xe8\xf2\xfc \xe2 \xef\xee\xe4\xf0\xe0\xe7\xe4\xe5\xeb\xe5\xed\xe8\xe5", "{FFFFFF}\xc7\xe0 \xe0\xea\xf2\xe8\xe2\xed\xee\xf1\xf2\xfc \xe2\xee \xf4\xf0\xe0\xea\xf6\xe8\xe8 \xe8 \xe2\xfb\xef\xee\xeb\xed\xe5\xed\xe8\xe5 \xe7\xe0\xe4\xe0\xed\xe8\xe9 \xec\xee\xe6\xed\xee \xef\xee\xeb\xf3\xf7\xe0\xf2\xfc \xee\xf7\xea\xe8 \xe4\xee\xe1\xeb\xe5\xf1\xf2\xe8.\n\n\xd1\xee\xe1\xe5\xf0\xe8\xf2\xe5 100 \xee\xf7\xea\xee\xe2, \xf7\xf2\xee\xe1\xfb \xef\xee\xeb\xf3\xf7\xe8\xf2\xfc \xe3\xf0\xe0\xec\xee\xf2\xf3, \xe1\xeb\xe0\xe3\xee\xe4\xe0\xf0\xf1\xf2\xe2\xe5\xed\xed\xee\xe5 \xef\xe8\xf1\xfc\xec\xee \xe8\xeb\xe8 \xe7\xed\xe0\xea \xee\xf2\xeb\xe8\xf7\xe8\xff.\n\n\xcd\xe0\xe1\xf0\xe0\xed\xed\xfb\xe5 \xef\xf0\xe5\xe4\xec\xe5\xf2\xfb \xec\xee\xe6\xed\xee \xe8\xf1\xef\xee\xeb\xfc\xe7\xee\xe2\xe0\xf2\xfc \xe4\xeb\xff \xe2\xf1\xf2\xf3\xef\xeb\xe5\xed\xe8\xff \xe2 \xef\xee\xe4\xf0\xe0\xe7\xe4\xe5\xeb\xe5\xed\xe8\xff.", "\xcd\xe0\xe7\xe0\xe4", "");
        return GIBDD_ShowDivision(playerid, listitem + 1);
    }
    if(dialogid == 1599)
    {
        if(!response) return GIBDD_OpenHR(playerid);
        return GIBDD_JoinDivision(playerid, GIBDD_SelectedDivision[playerid]);
    }
    if(dialogid == 1755) return response ? GIBDD_OpenHR(playerid) : 1;
    if(dialogid == 723)
    {
        if(!response) return 1;
        if(!GIBDD_IsMember(playerid) || !TeamDuty{playerid}) return 1;
        return GIBDD_TakeEquipment(playerid, listitem);
    }
    if(dialogid == 12 && GIBDD_InputMode[playerid] == 4)
    {
        GIBDD_InputMode[playerid] = 0;
        if(!response) return 1;
        new amount;
        if(sscanf(inputtext, "d", amount) || amount < 1 || amount > 100) return SCM(playerid, COLOR_RED, "[\xce\xf8\xe8\xe1\xea\xe0] {FFFFFF}\xc2\xe2\xe5\xe4\xe8\xf2\xe5 \xea\xee\xeb\xe8\xf7\xe5\xf1\xf2\xe2\xee \xee\xf2 1 \xe4\xee 100.");
        return GIBDD_StoreMakarov(playerid, amount);
    }
    if(dialogid == 1219 && GIBDD_InputMode[playerid])
    {
        new mode = GIBDD_InputMode[playerid];
        GIBDD_InputMode[playerid] = 0;
        if(!response) return 1;
        if(mode == 1)
        {
            new targetid;
            if(sscanf(inputtext, "u", targetid) || !IsPlayerConnected(targetid)) return GIBDD_Notify(playerid, "error", "\xce\xf8\xe8\xe1\xea\xe0", "\xcd\xe5\xe2\xe5\xf0\xed\xfb\xe9 ID \xe8\xe3\xf0\xee\xea\xe0", 2000);
            if(GetPlayerInterior(playerid) != 0 || GetPlayerVirtualWorld(playerid) != 0 || GetPlayerInterior(targetid) != 0 || GetPlayerVirtualWorld(targetid) != 0) return SCM(playerid, COLOR_GREEN, "[\xce\xf8\xe8\xe1\xea\xe0] {FFFFFF}\xc4\xe0\xed\xed\xe0\xff \xea\xee\xec\xe0\xed\xe4\xe0 \xed\xe5\xe4\xee\xf1\xf2\xf3\xef\xed\xe0 \xe2 \xe8\xed\xf2\xe5\xf0\xfc\xe5\xf0\xe5 / \xe8\xe3\xf0\xee\xea \xed\xe0\xf5\xee\xe4\xe8\xf2\xf1\xff \xe2 \xe8\xed\xf2\xe5\xf0\xfc\xe5\xf0\xe5.");
            new Float:x, Float:y, Float:z;
            GetPlayerPos(targetid, x, y, z);
            EnableGPSForPlayer(playerid, x, y, z);
            return SCMF(playerid, COLOR_VALIK, "[\xc8\xed\xf4\xee\xf0\xec\xe0\xf6\xe8\xff] {FFFFFF}\xd0\xe0\xe7\xfb\xf1\xea\xe8\xe2\xe0\xe5\xec\xfb\xe9 %s[%d] \xee\xf2\xec\xe5\xf7\xe5\xed \xed\xe0 \xea\xe0\xf0\xf2\xe5.", PN(targetid), targetid);
        }
        if(mode == 2)
        {
            new targetid = GIBDD_TicketOfficer[playerid], stars, reason[96];
            if(!IsPlayerConnected(targetid) || sscanf(inputtext, "P<,>ds[96]", stars, reason) || stars < 1 || stars > 6 || !reason[0]) return SCM(playerid, COLOR_RED, "[Ошибка] Формат: звезды, причина.");
            if(!ProxDetectorS(5.0, playerid, targetid)) return GIBDD_Notify(playerid, "error", "Ошибка", "Игрок слишком далеко", 1800);
            return callcmd::su(playerid, (str_f("%d %d %s", targetid, stars, reason)));
        }
        if(mode == 3)
        {
            new amount, crime, reason[96];
            if(sscanf(inputtext, "P<,>dds[96]", amount, crime, reason) || amount < 1 || amount > 10000 || crime < 0 || crime > 100 || !IsPlayerConnected(GIBDD_TicketOfficer[playerid])) return SCM(playerid, COLOR_RED, "[\xce\xf8\xe8\xe1\xea\xe0] {FFFFFF}\xcf\xf0\xee\xe2\xe5\xf0\xfc\xf2\xe5 \xf4\xee\xf0\xec\xe0\xf2 \xe2\xe2\xee\xe4\xe0.");
            new targetid = GIBDD_TicketOfficer[playerid];
            GIBDD_TicketAmount[targetid] = amount;
            GIBDD_TicketCrime[targetid] = crime;
            GIBDD_TicketOfficer[targetid] = playerid;
            SPD(targetid, 1820, DIALOG_STYLE_MSGBOX, "{F15F2C}\xd8\xf2\xf0\xe0\xf4", (str_f("{FFFFFF}\xd1\xee\xf2\xf0\xf3\xe4\xed\xe8\xea %s \xe2\xfb\xef\xe8\xf1\xe0\xeb \xe2\xe0\xec \xf8\xf2\xf0\xe0\xf4.\n\n\xd1\xf3\xec\xec\xe0: {FF8C00}%d \xf0\xf3\xe1\xe5\xe9\n\xd0\xe0\xe7\xec\xe5\xf0 \xf1\xef\xe8\xf1\xe0\xed\xe8\xff \xea\xf0\xe8\xec\xe8\xed\xe0\xeb\xfc\xed\xfb\xf5 \xee\xf7\xea\xee\xe2: {FF8C00}%d\n\xcf\xf0\xe8\xf7\xe8\xed\xe0: {FFFFFF}%s\n\n\xcf\xf0\xe8\xed\xff\xf2\xfc \xf8\xf2\xf0\xe0\xf4? \xcf\xf0\xe8 \xee\xf2\xea\xe0\xe7\xe5 \xf1\xf3\xec\xec\xe0 \xe1\xf3\xe4\xe5\xf2 \xe2\xe7\xfb\xf1\xea\xe0\xed\xe0 \xe2 \xe2\xe8\xe4\xe5 \xf8\xf2\xf0\xe0\xf4\xe0.", PN(playerid), amount, crime, reason)), "\xd1\xee\xe3\xeb\xe0\xf1\xe5\xed", "\xce\xf2\xea\xe0\xe7\xe0\xf2\xfc");
            f(global_str, 150, "%s \xef\xe5\xf0\xe5\xe4\xe0\xeb \xe1\xeb\xe0\xed\xea \xf8\xf2\xf0\xe0\xf4\xe0 %s", PN(playerid), PN(targetid));
            ProxDetector(25.0, playerid, global_str, COLOR_PURPLE);
            GIBDD_SaveData(targetid);
            return 1;
        }
    }
    if(dialogid == 1820)
    {
        new officer = GIBDD_TicketOfficer[playerid], amount = GIBDD_TicketAmount[playerid];
        if(!IsPlayerConnected(officer) || amount < 1) return 1;
        if(PI[playerid][pMoney] < amount) return SCM(playerid, COLOR_RED, "[\xce\xf8\xe8\xe1\xea\xe0] {FFFFFF}\xd3 \xe2\xe0\xf1 \xed\xe5\xf2 \xe4\xe5\xed\xe5\xe3 \xe4\xeb\xff \xf1\xef\xe8\xf1\xe0\xed\xe8\xff \xf8\xf2\xf0\xe0\xf4\xe0.");
        GiveMoney(playerid, -amount);
        if(response) GiveMoney(officer, amount);
        else SCM(playerid, COLOR_RED, "[\xc8\xed\xf4\xee\xf0\xec\xe0\xf6\xe8\xff] {FFFFFF}\xc2\xfb \xee\xf2\xea\xe0\xe7\xe0\xeb\xe8\xf1\xfc. \xd8\xf2\xf0\xe0\xf4 \xe2\xe7\xfb\xf1\xea\xe0\xed \xe0\xe2\xf2\xee\xec\xe0\xf2\xe8\xf7\xe5\xf1\xea\xe8.");
        GIBDD_CrimePoints[playerid] += GIBDD_TicketCrime[playerid];
        GIBDD_SaveData(playerid);
        GIBDD_TicketAmount[playerid] = GIBDD_TicketCrime[playerid] = 0;
        GIBDD_TicketOfficer[playerid] = INVALID_PLAYER_ID;
        return 1;
    }
    if(dialogid == 1606)
    {
        if(!response || listitem < 0 || listitem >= GIBDD_WantedCount[playerid]) return 1;
        new targetid = GIBDD_WantedTarget[playerid][listitem];
        if(!IsPlayerConnected(targetid)) return 1;
        new Float:x, Float:y, Float:z;
        GetPlayerPos(targetid, x, y, z);
        EnableGPSForPlayer(playerid, x, y, z);
        GIBDD_Notify(playerid, "information", "\xc8\xed\xf4\xee\xf0\xec\xe0\xf6\xe8\xff", "\xcf\xf3\xed\xea\xf2 \xd0\xe0\xe7\xfb\xf1\xea\xe8\xe2\xe0\xe5\xec\xfb\xe9 \xee\xf2\xec\xe5\xf7\xe5\xed \xed\xe0 \xea\xe0\xf0\xf2\xe5!", 5920);
        return SCMF(playerid, COLOR_VALIK, "[\xc8\xed\xf4\xee\xf0\xec\xe0\xf6\xe8\xff] {FFFFFF}GPS-\xec\xe5\xf2\xea\xe0 \xf3\xf1\xf2\xe0\xed\xee\xe2\xeb\xe5\xed\xe0 \xed\xe0 %s[%d].", PN(targetid), targetid);
    }
    return 0;
}

stock GIBDD_OnPickup(playerid, pickupid)
{
    if(pickupid == TeamDutyCP[TEAM_ARSPOLICE] && GIBDD_IsMember(playerid) && GIBDD_IsInBuilding(playerid)) return GIBDD_OpenLocker(playerid);
    return 0;
}

stock GIBDD_OnDynamicCP(playerid, checkpointid)
{
    if(checkpointid == GIBDD_StorageCP) return GIBDD_ShowStorageOptions(playerid);
    return 0;
}

stock GIBDD_OnSpawn(playerid)
{
    GIBDD_SelectedSkin[playerid] = -1;
    GIBDD_InputMode[playerid] = 0;
    GIBDD_StorageOpen[playerid] = false;
    GIBDD_TicketOfficer[playerid] = INVALID_PLAYER_ID;
    GIBDD_TicketAmount[playerid] = 0;
    GIBDD_TicketCrime[playerid] = 0;
    GIBDD_WantedCount[playerid] = 0;
    GIBDD_PromptState[playerid] = 0;
    if(!GIBDD_Loaded[playerid])
    {
        GIBDD_WorkSkin[playerid] = 0;
        GIBDD_PreviewSkin[playerid] = 0;
        GIBDD_Division[playerid] = 0;
        GIBDD_Merit[playerid] = 0;
        GIBDD_MeritStreak[playerid] = 0;
        GIBDD_MeritDay[playerid] = 0;
        GIBDD_MeritSpent[playerid] = 0;
        GIBDD_CrimePoints[playerid] = 0;
        if(pTemp[playerid][tAuthorized] && PI[playerid][pID] > 0)
            mysql_tquery(mysql, (str_f("SELECT * FROM `gibdd_arzamas` WHERE `account_id`=%d LIMIT 1", PI[playerid][pID])), "GIBDD_LoadData", "ii", playerid, PI[playerid][pID]);
    }
    else if(GIBDD_IsMember(playerid) && TeamDuty{playerid} && GIBDD_WorkSkin[playerid] > 0)
        SetPlayerSkinEx(playerid, GIBDD_WorkSkin[playerid]);
    return 1;
}

stock GIBDD_OnDisconnect(playerid)
{
    if(GIBDD_Loaded[playerid]) GIBDD_SaveData(playerid);
    GIBDD_Loaded[playerid] = false;
    GIBDD_StorageOpen[playerid] = false;
    GIBDD_InputMode[playerid] = 0;
    GIBDD_TicketOfficer[playerid] = INVALID_PLAYER_ID;
    return 1;
}

stock GIBDD_OnKeyStateChange(playerid, newkeys, oldkeys)
{
    if(!(newkeys & PRESS_ALT) || (oldkeys & PRESS_ALT)) return 0;
    if(!GIBDD_IsMember(playerid) || !GIBDD_IsInBuilding(playerid)) return 0;
    if(IsPlayerInRangeOfPoint(playerid, 3.0, -18.5825, -3.3981, 1601.0000))
        return GIBDD_OpenHR(playerid);
    return 0;
}

stock GIBDD_OnPlayerUpdate(playerid)
{
    if(!GIBDD_IsMember(playerid) || !GIBDD_IsInBuilding(playerid) || !IsPlayerInRangeOfPoint(playerid, 3.0, -18.5825, -3.3981, 1601.0000))
    {
        if(GIBDD_PromptState[playerid])
        {
            executeEvent(playerid, 0, "window.executeEvent('hud.interactionButton.initializeTitle', '[null]');");
            GIBDD_PromptState[playerid] = 0;
        }
        return 0;
    }
    if(!GIBDD_PromptState[playerid])
    {
        executeEvent(playerid, 0, "window.executeEvent('hud.interactionButton.initializeTitle', '[\"ALT\",\"\xca\xe0\xe4\xf0\xee\xe2\xee\xe5 \xe0\xe3\xe5\xed\xf2\xf1\xf2\xe2\xee\"]');");
        GIBDD_PromptState[playerid] = 1;
    }
    return 0;
}

stock GIBDD_GetWorkSkin(playerid)
{
    if(!GIBDD_Loaded[playerid]) return 0;
    return GIBDD_WorkSkin[playerid];
}
