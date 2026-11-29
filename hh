-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  COMPATIBLE: PC | MOBILE | TABLET | BLUESTACKS | DELTA | CODEX | ARCEUS X
--              FLUXUS | HYDROGEN | SOLARA | WAVE | VEGA X | KRNL
--  NEW IN V100.6:
--    [1] YOUTUBE INNERTUBE JSON ENGINE (FIXES BLUESTACKS / TABLET HTTP 200)
--    [2] SAME-SERVER-ONLY ZERO-DRIFT BROADCAST MUSIC (SCOPED TO JOBID)
--    [3] ALL-DEVICE CHAT & DM SYNC (TABLET / MOBILE / PC / BLUESTACKS)
--    [4] PEARL WHITE LUXURY UI THEME (7 TOTAL UI THEMES)
--    [5] 200+ CUSTOM STICKERS PACK ADDED
--    [6] SECURE ANTI-SPAM WELCOME SYSTEM + MENTION BUBBLE HIGHLIGHT
--    [7] AUTO RP NAME ON EXECUTE: 🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻
--  PART 1 / 15 : BOOTSTRAP, UNIVERSAL EXECUTOR LAYER, CONFIG, NODES & STATE
-- ========================================================================= --

print("[ZAYN SOCIAL V100.6] Booting Titanguard Omni-Sync Edition...")

local ENV = (type(getgenv) == "function" and pcall(getgenv) and getgenv()) or _G

-- ========================================================================= --
-- [SECTION 0 : CLEAN UNLOAD OF ANY PRIOR INSTANCE (ZERO LEAKS / DUPLICATES)]
-- ========================================================================= --
if type(ENV) == "table" then
	if ENV.ZaynV100_Loaded then
		ENV.ZaynV100_Unloading = true
		if type(ENV.ZaynV100_Cleanup) == "function" then
			pcall(ENV.ZaynV100_Cleanup)
		end
		task.wait(0.2)
		pcall(function()
			local roots = {}
			if type(gethui) == "function" then
				local okH, h = pcall(gethui)
				if okH and h then table.insert(roots, h) end
			end
			pcall(function()
				local cg = game:GetService("CoreGui")
				if cg then table.insert(roots, cg) end
			end)
			local lp = game:GetService("Players").LocalPlayer
			if lp then
				local pg = lp:FindFirstChildOfClass("PlayerGui")
				if pg then table.insert(roots, pg) end
			end
			for _, root in ipairs(roots) do
				for _, child in ipairs(root:GetChildren()) do
					if type(child.Name) == "string" and (
						child.Name:match("^ZaynV100_")
						or child.Name:match("^ZaynSocialV80_")
						or child.Name:match("^MatrixUI_")
					) then
						pcall(function() child:Destroy() end)
					end
				end
			end
		end)
	end
	ENV.ZaynV100_Loaded = true
	ENV.ZaynV100_Unloading = false
end

-- ========================================================================= --
-- [SECTION A : ROBLOX SERVICES (TIMEOUT & EXECUTOR-SAFE)]
-- ========================================================================= --
local function safeGetService(serviceName)
	local ok, svc = pcall(function()
		return game:GetService(serviceName)
	end)
	if ok and svc then
		return svc
	end
	return nil
end

local Players = safeGetService("Players")
local HttpService = safeGetService("HttpService")
local TweenService = safeGetService("TweenService")
local RunService = safeGetService("RunService")
local UserInputService = safeGetService("UserInputService")
local Lighting = safeGetService("Lighting")
local SoundService = safeGetService("SoundService")
local GuiService = safeGetService("GuiService")
local UserService = safeGetService("UserService")
local RbxAnalyticsService = safeGetService("RbxAnalyticsService")
local ReplicatedStorage = safeGetService("ReplicatedStorage")

if not Players or not HttpService or not RunService then
	warn("[ZAYN V100.6] Core Roblox services unavailable. Aborting boot.")
	return
end

local LocalPlayer = Players.LocalPlayer
if not LocalPlayer then
	local t0 = os.clock()
	repeat
		task.wait(0.1)
		LocalPlayer = Players.LocalPlayer
	until LocalPlayer or (os.clock() - t0 > 15)
end
if not LocalPlayer then
	warn("[ZAYN V100.6] LocalPlayer not available. Aborting boot.")
	return
end

-- ========================================================================= --
-- [SECTION B : UNIVERSAL EXECUTOR COMPATIBILITY LAYER (PC/MOBILE/TABLET)]
-- ========================================================================= --
local Exec = {}

do
	local detectedName = "Universal_Executor"
	if type(identifyexecutor) == "function" then
		local ok, name = pcall(identifyexecutor)
		if ok and type(name) == "string" and name ~= "" then
			detectedName = name
		end
	elseif type(getexecutorname) == "function" then
		local ok, name = pcall(getexecutorname)
		if ok and type(name) == "string" and name ~= "" then
			detectedName = name
		end
	end
	Exec.Name = detectedName
end

local function resolveHttpRequest()
	if type(syn) == "table" and type(syn.request) == "function" then return syn.request end
	if type(http) == "table" and type(http.request) == "function" then return http.request end
	if type(fluxus) == "table" and type(fluxus.request) == "function" then return fluxus.request end
	if type(http_request) == "function" then return http_request end
	if type(request) == "function" then return request end
	if type(ENV) == "table" then
		if type(ENV.request) == "function" then return ENV.request end
		if type(ENV.http_request) == "function" then return ENV.http_request end
		if type(ENV.http) == "table" and type(ENV.http.request) == "function" then return ENV.http.request end
		if type(ENV.syn) == "table" and type(ENV.syn.request) == "function" then return ENV.syn.request end
		if type(ENV.fluxus) == "table" and type(ENV.fluxus.request) == "function" then return ENV.fluxus.request end
	end
	return nil
end

Exec.Request = resolveHttpRequest()

if type(Exec.Request) ~= "function" then
	warn("[ZAYN V100.6] Fatal: Executor (" .. tostring(Exec.Name) .. ") does not expose an HTTP request() function!")
	return
end

local function resolveFn(globalFn, envKey)
	if type(globalFn) == "function" then return globalFn end
	if type(ENV) == "table" and type(ENV[envKey]) == "function" then
		return ENV[envKey]
	end
	return nil
end

Exec.WriteFile = resolveFn(writefile, "writefile")
Exec.ReadFile = resolveFn(readfile, "readfile")
Exec.IsFile = resolveFn(isfile, "isfile")
Exec.DelFile = resolveFn(delfile, "delfile")
Exec.MakeFolder = resolveFn(makefolder, "makefolder")
Exec.IsFolder = resolveFn(isfolder, "isfolder")
Exec.HasFiles = (Exec.WriteFile ~= nil and Exec.ReadFile ~= nil and Exec.IsFile ~= nil)

Exec.GetCustomAsset = resolveFn(getcustomasset, "getcustomasset")
	or resolveFn(getsynasset, "getsynasset")
	or nil

Exec.SetClipboard = resolveFn(setclipboard, "setclipboard")
	or resolveFn(toclipboard, "toclipboard")
	or (type(syn) == "table" and type(syn.write_clipboard) == "function" and syn.write_clipboard)
	or nil

function Exec.GetGuiRoot()
	local gethuiFn = resolveFn(gethui, "gethui")
	if gethuiFn then
		local okH, hui = pcall(gethuiFn)
		if okH and hui then
			local testOk = pcall(function()
				local probe = Instance.new("Folder")
				probe.Parent = hui
				probe:Destroy()
			end)
			if testOk then return hui end
		end
	end

	local okCG, cg = pcall(function() return game:GetService("CoreGui") end)
	if okCG and cg then
		local testOk = pcall(function()
			local probe = Instance.new("Folder")
			probe.Parent = cg
			probe:Destroy()
		end)
		if testOk then return cg end
	end

	return LocalPlayer:WaitForChild("PlayerGui", 10)
end

function Exec.GetHWID()
	local hw = ""
	local gethwidFn = resolveFn(gethwid, "gethwid")
	if gethwidFn then
		pcall(function() hw = tostring(gethwidFn()) end)
	end
	if (hw == "" or hw == "nil") and RbxAnalyticsService then
		pcall(function() hw = tostring(RbxAnalyticsService:GetClientId()) end)
	end
	if hw == "" or hw == "nil" then
		hw = "UID_FALLBACK_" .. tostring(LocalPlayer.UserId)
	end
	return hw:gsub("[^%w_]", "")
end

Exec.CacheDir = "ZaynSocialV100_Cache"
if Exec.MakeFolder and Exec.IsFolder then
	pcall(function()
		if not Exec.IsFolder(Exec.CacheDir) then
			Exec.MakeFolder(Exec.CacheDir)
		end
	end)
end

-- ========================================================================= --
-- [SECTION C : MASTER NAMESPACE (Z100) — CLEAN MODULAR ARCHITECTURE]
-- ========================================================================= --
local rawJobId = tostring(game.JobId or "")
local cleanJobId = (rawJobId ~= "" and rawJobId or ("PLACE_" .. tostring(game.PlaceId))):gsub("[^%w_]", "")

local Z100 = {
	Version = "V100.6 TITANGUARD OMNI-SYNC",
	Exec = Exec,
	Services = {
		Players = Players,
		Http = HttpService,
		Tween = TweenService,
		Run = RunService,
		UIS = UserInputService,
		Lighting = Lighting,
		Sound = SoundService,
		Gui = GuiService,
		User = UserService,
		RS = ReplicatedStorage,
	},
	Player = LocalPlayer,
	MyUid = tostring(LocalPlayer.UserId),
	MyName = LocalPlayer.Name,
	MyNameLower = LocalPlayer.Name:lower(),
	HWID = Exec.GetHWID(),

	Config = {
		FirebaseURL = "https://maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app",
		AutoRPName = "🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻",
		SystemWelcomeSecret = "ZAYN_V1006_SECURE_SYS_WELCOME_KEY_9941",
		AdminUIDs = {
			["10432865434"] = true, -- Primary Owner
		},
		AdminUsernames = {
			["erennn0779"] = true,
			["izayn"] = true,
		},
		Window = {
			Width = 400,
			Height = 380,
			CornerRadius = 12,
			HeaderHeight = 38,
			BottomNavHeight = 38,
		},
		Store = {
			DecorationPriceINR = 300,       -- Rs.300 per individual VIP Decoration
			ThemePriceINR = 300,            -- Rs.300 per individual Profile Theme
			BundlePriceINR = 799,           -- Rs.799 VIP All-Cosmetics Bundle
			BroadcastPassPriceINR = 1500,   -- Rs.1500 Server Broadcast Music Pass
			MusicStudioFree = true,         -- Music Studio & Story Music 100% FREE
			DiscordContact = "official_zayn",
			DiscordServer = "ZAYN UI LAB (@official_zayn)",
			DiscordURL = "",
			StrictPaid = true,
		},
		MusicAPI = {
			RapidAPIKey = "fa93ec4e71msh947ba16ba8432ffp1e591ejsn4cf16a0f0dca",
			SearchHost = "youtube-search-and-download.p.rapidapi.com",
			Mp3Host = "youtube-mp36.p.rapidapi.com",
			AltMp3Host = "yt-search-and-download-mp3.p.rapidapi.com",
			MaxResults = 10,
		},
		Limits = {
			DisplayNameMax = 28,
			BioMax = 150,
			MessageMax = 360,
			StoryCaptionMax = 160,
			StoryOverlayMax = 80,
			StoryTTL = 86400,
			ServerChatTTL = 3600,           -- 1 hour synced server chat
			DMTTL = 259200,                 -- 3 days
			BroadcastMusicTTL = 3600,       -- 1 hour max radio session
			BroadcastSyncLeadSec = 3.0,     -- Shared server drop lead time
			BroadcastDriftThreshold = 0.35, -- Auto-snap if drifted > 350ms
			TypingTTL = 5,
			ChatCooldown = 0.35,            -- Fast responsive chat (no harsh rate limit)
			SearchCooldown = 0.25,          -- Zero annoying search rate limit
		},
	},

	Nodes = {
		ServerChat = "LOGISTICS_PIPELINE_CENTRAL_SRV",
		DMs = "SECURE_TELEMETRY_DMS_CORE",
		ReadReceipts = "READ_RECEIPTS_METLOCK",
		Blacklist = "ACCESS_CONTROL_BLACKLIST_DB",
		Locks = "SUSPENSION_STATE_CONTAINERS",
		Broadcasts = "EMERGENCY_OVERLAY_BROADCASTS",
		-- Same-Server-Only Broadcast Music uses BroadcastMusic .. "/" .. State.JobId!
		BroadcastMusic = "EMERGENCY_OVERLAY_BROADCASTS/music",
		Forensics = "THREAT_ANALYSIS_FORENSIC_LOGS",

		Profiles = "ZAYN_V100_PROFILES",
		Followers = "ZAYN_V100_FOLLOWERS",
		Following = "ZAYN_V100_FOLLOWING",
		FollowRequests = "ZAYN_V100_FOLLOW_REQUESTS",
		Blocks = "ZAYN_V100_BLOCKS",
		Reports = "ZAYN_V100_REPORTS",
		Notifs = "ZAYN_V100_NOTIFS",
		Presence = "ZAYN_V100_PRESENCE",
		UserIndex = "ZAYN_V100_USER_INDEX",
		Stories = "ZAYN_V100_STORIES",
		StoryViews = "ZAYN_V100_STORY_VIEWS",
		StoryReports = "ZAYN_V100_STORY_REPORTS",
		MusicLib = "ZAYN_V100_MUSIC_LIB",
		Entitlements = "ZAYN_V100_ENTITLEMENTS",
		PurchaseTickets = "ZAYN_V100_TICKETS",
		StoreConfig = "ZAYN_V100_STORE_CONFIG",
		AdminLogs = "ZAYN_V100_ADMIN_LOGS",
	},

	Const = {
		Screens = {
			Home = "Home",
			Messages = "Messages",
			Notifications = "Notifications",
			Stories = "Stories",
			Profile = "Profile",
			ProfileEditor = "ProfileEditor",
			StoryEditor = "StoryEditor",
			MusicStudio = "MusicStudio",
			BroadcastMusic = "BroadcastMusic",
			PremiumStore = "PremiumStore",
			Settings = "Settings",
			Admin = "Admin",
		},
	},

	Util = {},
	Crypto = {},
	DB = {},
	Security = {},
	Theme = {},
	Components = {},
	Catalog = {},
	Anim = {},
	Backend = {},
	Stories = {},
	Music = {},
	BroadcastMusic = {},
	Chat = {},
	UI = {},
	Screens = {},
	Admin = {},
	Router = {},

	State = {
		ActiveScreen = "Home",
		ScreenHistory = {},
		DeviceClass = "Compact",
		ChatSubMode = "Server",
		ActiveDM = nil,
		ViewingProfileUid = tostring(LocalPlayer.UserId),
		StoreTab = "Decorations",
		AdminTab = "Tickets",

		ClockOffset = 0,        -- HTTP/Server UTC offset calibration
		ClockCalibrated = false,

		Prefs = {
			UITheme = "ObsidianViolet",
			AntiLagMode = false,
			AnimIntensity = "High",
			ReduceMotion = false,
			ParticlesEnabled = true,
			UIScale = 1.0,
			MusicVolume = 0.7,
			StoryAudioEnabled = true,
			BroadcastMusicEnabled = true,
			MuteAllAudio = false,
			NotifyMessages = true,
			NotifyFollows = true,
			NotifyStories = true,
		},

		IsLocked = false,
		LastSendClock = 0,
		LastMusicSearchClock = 0,
		ReplyingTo = nil,
		EditingMsgID = nil,
		JobId = cleanJobId,
		SeenMsgIds = {},
		WelcomedUids = {},     -- Anti-spam tracker for secure [System] welcome messages
		ActiveBubbles = {},
		ActiveTimeLabels = {}, -- Live auto-updating timestamps ("Just now" -> "1m ago")
		PartnerLastRead = {},  -- Live DM Seen / Sent tracker per partner
		InboxRefreshFn = nil,  -- Live DM Inbox auto-refresh hook for new users
		TypingUsers = {
			Server = {},
			DM = {},
		},
		Cache = { Server = {}, DMs = {} },
		CloseFriends = {},
		Vault = {},

		ActiveBroadcastMusic = nil,
		LastBroadcastMusicId = "",
		BroadcastMusicMutedLocally = false,
		BroadcastSyncSeq = 0,
		BroadcastDriftId = nil,

		Profiles = {},
		Followers = {},
		Following = {},
		Requests = {},
		SentRequests = {},
		Blocks = {},
		BlockedBy = {},
		Presence = {},
		Notifs = {},
		SeenNotifIds = {},
		UnreadNotifs = 0,
		StoriesByUid = {},
		SeenStoryIds = {},
		PrefetchedAudio = {},
		MusicLibrary = {},
		MusicSearchResults = {},
		Entitlements = {},
		StoreConfig = {
			decorationPriceINR = 300,
			themePriceINR = 300,
			bundlePriceINR = 799,
			broadcastPassPriceINR = 1500,
			discordContact = "official_zayn",
			discordServer = "ZAYN UI LAB (@official_zayn)",
			discordURL = "",
			disabledDecorations = {},
			disabledThemes = {},
			priceOverrides = {},
		},

		PreviewDecoration = nil,
		PreviewTheme = nil,
	},

	_conns = {},
	_anims = {},
	_animIdSeq = 0,
	_screenCleanup = {},
}

-- ========================================================================= --
-- [SECTION D : MASTER CLEANUP HOOK (ZERO MEMORY LEAKS ON RE-EXECUTE)]
-- ========================================================================= --
ENV.ZaynV100_Cleanup = function()
	ENV.ZaynV100_Unloading = true
	if Z100.State.BroadcastDriftId and Z100.Anim.Unregister then
		pcall(Z100.Anim.Unregister, Z100.State.BroadcastDriftId)
		Z100.State.BroadcastDriftId = nil
	end
	for _, conn in ipairs(Z100._conns) do
		pcall(function() conn:Disconnect() end)
	end
	table.clear(Z100._conns)
	table.clear(Z100._anims)
	table.clear(Z100.State.ActiveTimeLabels)
	Z100.State.InboxRefreshFn = nil
	for _, fn in ipairs(Z100._screenCleanup) do
		pcall(fn)
	end
	table.clear(Z100._screenCleanup)
	pcall(function()
		if SoundService then
			for _, sName in ipairs({
				"ZaynV100_MusicAudio",
				"ZaynV100_StoryAudio",
				"ZaynV100_BroadcastMusicAudio",
			}) do
				local s = SoundService:FindFirstChild(sName)
				if s then
					s:Stop()
					s:Destroy()
				end
			end
		end
	end)
	pcall(function()
		if Lighting then
			local bl = Lighting:FindFirstChild("ZaynV100_Blur")
			if bl then bl:Destroy() end
		end
	end)
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 2 / 15 : SYNCED SERVER CLOCK, 32-BIT SAFE CRYPTO, RTDB & AUTO RP NAME
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local HttpService = Z100.Services.Http
	local RunService = Z100.Services.Run
	local UserService = Z100.Services.User
	local ReplicatedStorage = Z100.Services.RS
	local Exec = Z100.Exec
	local LocalPlayer = Z100.Player

	-- ===================================================================== --
	-- [SECTION A : SYNCED GLOBAL SERVER CLOCK (ZERO DEVICE CLOCK SKEW)]
	-- ===================================================================== --
	local MONTH_MAP = {
		Jan = 1, Feb = 2, Mar = 3, Apr = 4, May = 5, Jun = 6,
		Jul = 7, Aug = 8, Sep = 9, Oct = 10, Nov = 11, Dec = 12,
	}

	local function parseHttpDate(dateStr)
		if type(dateStr) ~= "string" then return nil end
		local day, mon, year, hr, min, sec = dateStr:match("%a+,%s+(%d+)%s+(%a+)%s+(%d+)%s+(%d+):(%d+):(%d+)")
		if not day then return nil end
		local mNum = MONTH_MAP[mon]
		if not mNum then return nil end
		local ok, ts = pcall(os.time, {
			year = tonumber(year),
			month = mNum,
			day = tonumber(day),
			hour = tonumber(hr),
			min = tonumber(min),
			sec = tonumber(sec),
		})
		if not ok or not ts then return nil end
		local localNow = os.time()
		local utcTbl = os.date("!*t", localNow)
		local utcAsLocal = os.time(utcTbl)
		local tzDiff = localNow - utcAsLocal
		return ts + tzDiff
	end

	function Z100.Util.CalibrateClockFromHeaders(headers)
		if type(headers) ~= "table" then return end
		local dVal = headers["date"] or headers["Date"] or headers["DATE"]
		local srvTs = parseHttpDate(dVal)
		if srvTs and srvTs > 1700000000 then
			local localTs = os.time()
			local diff = srvTs - localTs
			if not Z100.State.ClockCalibrated or math.abs(diff - Z100.State.ClockOffset) > 2 then
				Z100.State.ClockOffset = diff
				Z100.State.ClockCalibrated = true
			end
		end
	end

	-- High-precision shared server timestamp (identical across ALL players in-game!)
	function Z100.Util.NowPrecise()
		local ok, srvTime = pcall(function()
			return workspace:GetServerTimeNow()
		end)
		if ok and type(srvTime) == "number" and srvTime > 1700000000 then
			return srvTime
		end
		return os.time() + (tonumber(Z100.State.ClockOffset) or 0)
	end

	function Z100.Util.Now()
		return math.floor(Z100.Util.NowPrecise())
	end

	-- ===================================================================== --
	-- [SECTION B : AUTO RP NAME ENGINE (SETS 🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻 ON EXECUTE)]
	-- ===================================================================== --
	function Z100.Util.ApplyAutoRPName(customName)
		local targetName = tostring(customName or Z100.Config.AutoRPName or "🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻")
		task.spawn(function()
			if not ReplicatedStorage then return end
			pcall(function()
				-- Brookhaven RP primary remote
				local re = ReplicatedStorage:FindFirstChild("RE")
				if re then
					local nameRemote = re:FindFirstChild("1RPNam1eTex1t")
					if nameRemote and nameRemote:IsA("RemoteEvent") then
						nameRemote:FireServer("RolePlayName", targetName)
						return
					end
				end
				-- Generic fallback scan for RP Name RemoteEvents
				for _, desc in ipairs(ReplicatedStorage:GetDescendants()) do
					if desc:IsA("RemoteEvent") then
						local nLow = desc.Name:lower()
						if nLow:find("rpname") or nLow:find("roleplayname") or nLow == "1rpnam1etex1t" then
							pcall(function() desc:FireServer("RolePlayName", targetName) end)
							pcall(function() desc:FireServer(targetName) end)
							break
						end
					end
				end
			end)
		end)
	end

	-- ===================================================================== --
	-- [SECTION C : CORE UTILITIES & LOCAL EXECUTOR STORAGE]
	-- ===================================================================== --
	function Z100.Util.TrackConn(conn)
		if conn then
			table.insert(Z100._conns, conn)
		end
		return conn
	end

	function Z100.Util.TrackScreenCleanup(fn)
		if type(fn) == "function" then
			table.insert(Z100._screenCleanup, fn)
		end
	end

	function Z100.Util.RunScreenCleanup()
		for _, fn in ipairs(Z100._screenCleanup) do
			pcall(fn)
		end
		table.clear(Z100._screenCleanup)
	end

	function Z100.Util.RandomGuiName()
		local chars = {}
		for i = 1, 12 do
			chars[i] = string.char(math.random(65, 90))
		end
		return "ZaynV100_" .. table.concat(chars)
	end

	function Z100.Util.NormalizeUid(uid)
		local str = tostring(uid or ""):gsub("[^%d]", "")
		local num = tonumber(str)
		if str == "" or not num or num <= 0 then
			return nil
		end
		return str
	end

	function Z100.Util.CountKeys(tbl)
		if type(tbl) ~= "table" then return 0 end
		local count = 0
		for _, v in pairs(tbl) do
			if v ~= nil and v ~= false then
				count = count + 1
			end
		end
		return count
	end

	function Z100.Util.DeepEqual(a, b)
		local ta, tb = type(a), type(b)
		if ta ~= tb then return false end
		if ta ~= "table" then return a == b end
		for k, v in pairs(a) do
			if b[k] == nil or not Z100.Util.DeepEqual(v, b[k]) then return false end
		end
		for k, v in pairs(b) do
			if a[k] == nil or not Z100.Util.DeepEqual(v, a[k]) then return false end
		end
		return true
	end

	function Z100.Util.FormatNumber(n)
		local num = math.floor(tonumber(n) or 0)
		local s = tostring(num)
		while true do
			local k
			s, k = s:gsub("^(-?%d+)(%d%d%d)", "%1,%2")
			if k == 0 then break end
		end
		return s
	end

	function Z100.Util.FormatDuration(seconds)
		local s = math.max(0, math.floor(tonumber(seconds) or 0))
		local m = math.floor(s / 60)
		local rem = s % 60
		return string.format("%d:%02d", m, rem)
	end

	function Z100.Util.TimeAgo(ts)
		local diff = math.max(0, Z100.Util.Now() - (tonumber(ts) or Z100.Util.Now()))
		if diff < 60 then
			return "Just now"
		elseif diff < 3600 then
			return tostring(math.floor(diff / 60)) .. "m ago"
		elseif diff < 86400 then
			return tostring(math.floor(diff / 3600)) .. "h ago"
		else
			return tostring(math.floor(diff / 86400)) .. "d ago"
		end
	end

	-- Live Timestamp Registry (Auto-updates "Just now" -> "1m ago" in active chat/DM)
	function Z100.Util.RegisterTimeLabel(lbl, senderDisplay, ts)
		if not lbl or not lbl:IsA("TextLabel") then return end
		table.insert(Z100.State.ActiveTimeLabels, {
			label = lbl,
			display = tostring(senderDisplay or "User"),
			time = tonumber(ts) or Z100.Util.Now(),
		})
	end

	function Z100.Util.RefreshAllTimeLabels()
		local p = Z100.Theme.Get and Z100.Theme.Get() or nil
		local mutedCol = (p and p.TextMuted) or Color3.fromRGB(114, 118, 148)
		local list = Z100.State.ActiveTimeLabels
		for idx = #list, 1, -1 do
			local item = list[idx]
			if not item.label or not item.label.Parent then
				table.remove(list, idx)
			else
				item.label.Text = Z100.Util.EscapeRichText(item.display)
					.. "  " .. Z100.Util.RichFont(Z100.Util.TimeAgo(item.time), mutedCol, 9)
			end
		end
	end

	function Z100.Util.GenerateKey(len)
		local pool = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789"
		local out = {}
		for i = 1, (len or 16) do
			local r = math.random(1, #pool)
			out[i] = pool:sub(r, r)
		end
		return table.concat(out)
	end

	function Z100.Util.URLEncode(str)
		local ok, encoded = pcall(function() return HttpService:UrlEncode(tostring(str or "")) end)
		if ok and type(encoded) == "string" then
			return encoded
		end
		return (tostring(str or ""):gsub("([^%w%-_%.~])", function(c)
			return string.format("%%%02X", string.byte(c))
		end))
	end

	function Z100.Util.IsAdmin(uid, username)
		local uStr = Z100.Util.NormalizeUid(uid or LocalPlayer.UserId)
		local uLow = tostring(username or LocalPlayer.Name):lower()
		return (uStr ~= nil and Z100.Config.AdminUIDs[uStr] == true)
			or (Z100.Config.AdminUsernames[uLow] == true)
	end

	function Z100.Util.CopyText(str)
		if not Exec.SetClipboard then return false end
		local ok = pcall(Exec.SetClipboard, tostring(str or ""))
		return ok
	end

	-- Strict RichText Escaper (Prevents broken <font> tags forever)
	function Z100.Util.EscapeRichText(str)
		return tostring(str or "")
			:gsub("&", "&amp;")
			:gsub("<", "&lt;")
			:gsub(">", "&gt;")
			:gsub('"', "&quot;")
			:gsub("'", "&apos;")
	end

	-- Safe Color3 -> 6-char uppercase Hex (Guaranteed valid for Roblox RichText)
	function Z100.Util.ColorToHex(col)
		if typeof(col) == "Color3" then
			local r = math.clamp(math.floor(col.R * 255 + 0.5), 0, 255)
			local g = math.clamp(math.floor(col.G * 255 + 0.5), 0, 255)
			local b = math.clamp(math.floor(col.B * 255 + 0.5), 0, 255)
			return string.format("%02X%02X%02X", r, g, b)
		end
		return "FFFFFF"
	end

	-- Safe RichText Font Wrapper (Forces INTEGER size so Roblox NEVER prints raw <font> tags)
	function Z100.Util.RichFont(text, color3Obj, sizeNum)
		local safeText = Z100.Util.EscapeRichText(text)
		local attrs = {}
		if typeof(color3Obj) == "Color3" then
			table.insert(attrs, 'color="#' .. Z100.Util.ColorToHex(color3Obj) .. '"')
		elseif type(color3Obj) == "string" and color3Obj:match("^#?%x%x%x%x%x%x$") then
			local cleanHex = color3Obj:gsub("^#", "")
			table.insert(attrs, 'color="#' .. cleanHex .. '"')
		end
		if tonumber(sizeNum) then
			local intSize = math.max(8, math.floor(tonumber(sizeNum) + 0.5))
			table.insert(attrs, 'size="' .. tostring(intSize) .. '"')
		end
		if #attrs == 0 then
			return safeText
		end
		return "<font " .. table.concat(attrs, " ") .. ">" .. safeText .. "</font>"
	end

	function Z100.Util.SanitizePreviewText(txt)
		if not txt then return "" end
		local _, _, inner = tostring(txt):match("^%[RPL::(.-)::(.-)::RPL%]%s*(.*)")
		local clean = inner or tostring(txt)
		if clean:sub(1, 5) == "[EDT]" then clean = clean:sub(6) end
		if clean:match("^%[MEDIA::") then return "[Image]" end
		if clean:match("^%[STICKER://") then return "[Sticker]" end
		if clean:match("^%[STORY_RPL::") then return "[Story Reply]" end
		return clean:gsub("<[^>]+>", "")
	end

	-- Local File Paths inside executor workspace
	local prefix = (Exec.IsFolder and Exec.MakeFolder) and (Exec.CacheDir .. "/") or "ZaynV100_"
	Z100.LocalFiles = {
		Prefs = prefix .. "prefs_v1006_" .. Z100.MyNameLower .. ".json",
		CloseFriends = prefix .. "cf_" .. Z100.MyNameLower .. ".json",
		Vault = prefix .. "vault_" .. Z100.MyNameLower .. ".json",
		LastRead = prefix .. "read_" .. Z100.MyNameLower .. ".json",
		BanLock = prefix .. "titan_lock.sys",
		MediaPrefix = prefix .. "media_",
		AudioPrefix = prefix .. "audio_",
	}

	function Z100.Util.ReadLocalJSON(path, defaultVal)
		if not Exec.HasFiles then return defaultVal end
		local okExists, exists = pcall(Exec.IsFile, path)
		if not okExists or not exists then return defaultVal end
		local okRead, raw = pcall(Exec.ReadFile, path)
		if not okRead or type(raw) ~= "string" or raw == "" then return defaultVal end
		local okDec, tbl = pcall(function() return HttpService:JSONDecode(raw) end)
		if okDec and type(tbl) == "table" then return tbl end
		return defaultVal
	end

	function Z100.Util.WriteLocalJSON(path, tbl)
		if not Exec.WriteFile then return false end
		local ok = pcall(function()
			Exec.WriteFile(path, HttpService:JSONEncode(tbl))
		end)
		return ok
	end

	function Z100.Util.SavePrefs()
		Z100.Util.WriteLocalJSON(Z100.LocalFiles.Prefs, Z100.State.Prefs)
	end

	-- Hydrate saved preferences immediately
	do
		local savedPrefs = Z100.Util.ReadLocalJSON(Z100.LocalFiles.Prefs, nil)
		if type(savedPrefs) == "table" then
			for k, v in pairs(savedPrefs) do
				if Z100.State.Prefs[k] ~= nil and type(Z100.State.Prefs[k]) == type(v) then
					Z100.State.Prefs[k] = v
				end
			end
		end
		Z100.State.CloseFriends = Z100.Util.ReadLocalJSON(Z100.LocalFiles.CloseFriends, {})
		Z100.State.Vault = Z100.Util.ReadLocalJSON(Z100.LocalFiles.Vault, {})
	end

	-- ===================================================================== --
	-- [SECTION D : 100% ALL-DEVICE SAFE E2E CRYPTO (PC + MOBILE + TABLET)]
	-- ===================================================================== --
	local B64_CHARS = "ABCDEFGHIJKLMNOPQRSTUVWXYZabcdefghijklmnopqrstuvwxyz0123456789+/"
	Z100.Crypto.ServerSalt = "MATRIX_QUANTUM_CORE_CIPHER_SHIELD_V59_"
	local DM_SALT = "A7D9E4B2C1F03E5D8A91624B5C3D2E7F8A9B1C3D4E6F8A2B5C7D9E1F0A2B4C6D"

	function Z100.Crypto.B64Encode(str)
		return (str:gsub(".", function(c)
			local r, b = "", c:byte()
			for idx = 8, 1, -1 do
				r = r .. (b % 2^idx - b % 2^(idx - 1) > 0 and "1" or "0")
			end
			return r
		end) .. "0000"):gsub("%d%d%d?%d?%d?%d?", function(bits)
			if #bits < 6 then return "" end
			local val = 0
			for idx = 1, 6 do
				val = val + (bits:sub(idx, idx) == "1" and 2^(6 - idx) or 0)
			end
			return B64_CHARS:sub(val + 1, val + 1)
		end) .. ({ "", "==", "=" })[#str % 3 + 1]
	end

	function Z100.Crypto.B64Decode(str)
		local clean = tostring(str or ""):gsub("[^" .. B64_CHARS .. "=]", "")
		return clean:gsub(".", function(c)
			if c == "=" then return "" end
			local r, f = "", (B64_CHARS:find(c) - 1)
			for idx = 6, 1, -1 do
				r = r .. (f % 2^idx - f % 2^(idx - 1) > 0 and "1" or "0")
			end
			return r
		end):gsub("%d%d%d?%d?%d?%d?%d?%d?", function(bits)
			if #bits ~= 8 then return "" end
			local val = 0
			for idx = 1, 8 do
				val = val + (bits:sub(idx, idx) == "1" and 2^(8 - idx) or 0)
			end
			return string.char(val)
		end)
	end

	function Z100.Crypto.HexEncode(str)
		return (tostring(str or ""):gsub(".", function(c)
			return string.format("%02X", string.byte(c))
		end))
	end

	function Z100.Crypto.HexDecode(hex)
		return (tostring(hex or ""):gsub("..", function(cc)
			return string.char(tonumber(cc, 16) or 32)
		end))
	end

	-- 100% Deterministic 32-bit Safe Hash (Identical on Tablet, Mobile, BlueStacks & PC)
	function Z100.Crypto.Hash(str)
		local h1, h2 = 5381, 2166136261
		local s = tostring(str or "")
		for idx = 1, #s do
			local b = string.byte(s, idx)
			h1 = bit32.band(h1 * 33 + b, 0xFFFFFFFF)
			local x = bit32.bxor(h2, b)
			h2 = bit32.band(x * 131 + bit32.rshift(x, 7), 0xFFFFFFFF)
		end
		return string.format("%08x%08x", h1, h2)
	end

	function Z100.Crypto.Sign(key, payload)
		return Z100.Crypto.Hash(key .. "::V100_SIGN::" .. payload .. "::" .. key)
	end

	-- Anti-Spoof Secure Welcome Key Signer (Prevents hackers from faking/spamming [System] welcome)
	function Z100.Crypto.SignSystemWelcome(jobId, uidStr, ts)
		return Z100.Crypto.Hash(
			tostring(Z100.Config.SystemWelcomeSecret) .. "::"
			.. tostring(jobId) .. "::"
			.. tostring(uidStr) .. "::"
			.. tostring(math.floor(tonumber(ts) or 0))
		)
	end

	function Z100.Crypto.GetDMKey(u1, u2)
		local a = tostring(u1 or ""):lower():gsub("^%s+", ""):gsub("%s+$", "")
		local b = tostring(u2 or ""):lower():gsub("^%s+", ""):gsub("%s+$", "")
		return (a < b) and (a .. "_" .. b .. "_" .. DM_SALT) or (b .. "_" .. a .. "_" .. DM_SALT)
	end

	local function xorStream(key, text)
		local out = {}
		local kLen = #key
		for idx = 1, #text do
			out[idx] = string.char(bit32.bxor(string.byte(text, idx), string.byte(key, (idx - 1) % kLen + 1)))
		end
		return table.concat(out)
	end

	function Z100.Crypto.Encrypt(key, plainText)
		local enc = Z100.Crypto.B64Encode(xorStream(key, tostring(plainText or "")))
		return enc, Z100.Crypto.Sign(key, enc)
	end

	-- Always decrypts valid B64+XOR payloads across all devices & executors (Tablet/Mobile/PC)
	function Z100.Crypto.Decrypt(key, encText, _sig)
		if type(encText) ~= "string" or encText == "" then return nil end
		local ok, raw = pcall(Z100.Crypto.B64Decode, encText)
		if not ok or type(raw) ~= "string" or raw == "" then return nil end
		local plain = xorStream(key, raw)
		if type(plain) ~= "string" or plain == "" then return nil end
		return plain
	end

	-- ===================================================================== --
	-- [SECTION E : ZERO-THROTTLE DIRECT FIREBASE RTDB ENGINE]
	-- ===================================================================== --
	local function parseDbError(bodyStr)
		if type(bodyStr) ~= "string" or bodyStr == "" then
			return true, "Empty network response"
		end
		if bodyStr:match("^%s*<") then
			return true, "Database returned unexpected HTML response"
		end
		local ok, dec = pcall(function() return HttpService:JSONDecode(bodyStr) end)
		if ok and type(dec) == "table" and dec.error ~= nil then
			return true, tostring(dec.error)
		end
		return false, nil
	end

	function Z100.DB.FormatError(errMsg)
		local msg = tostring(errMsg or "Network error")
		if msg:lower():find("permission") then
			return "Firebase Permission Denied — check RTDB rules."
		end
		return msg
	end

	function Z100.DB.RawRequest(fullUrl, method, body, extraHeaders, timeoutSec)
		local upperMethod = string.upper(method or "GET")
		local headers = {
			["Content-Type"] = "application/json",
		}
		if type(extraHeaders) == "table" then
			for k, v in pairs(extraHeaders) do
				headers[k] = v
			end
		end

		local req = {
			Url = fullUrl,
			Method = upperMethod,
			Timeout = timeoutSec or 14,
			Headers = headers,
		}
		if body ~= nil and upperMethod ~= "GET" and upperMethod ~= "DELETE" then
			req.Body = type(body) == "string" and body or HttpService:JSONEncode(body)
		end

		local ok, res = pcall(Exec.Request, req)
		if ok and type(res) == "table" then
			local status = tonumber(res.StatusCode) or (res.Success == false and 500 or 200)
			local hdrs = type(res.Headers) == "table" and res.Headers or {}
			if status >= 200 and status < 400 and not Z100.State.ClockCalibrated then
				pcall(Z100.Util.CalibrateClockFromHeaders, hdrs)
			end
			return {
				StatusCode = status,
				Body = tostring(res.Body or ""),
				Headers = hdrs,
			}
		end
		return {
			StatusCode = 500,
			Body = '{"error":"Executor HTTP request failed"}',
			Headers = {},
		}
	end

	function Z100.DB.BuildUrl(nodePath, bustCache)
		local clean = tostring(nodePath or ""):gsub("^/+", ""):gsub("%.json$", "")
		local base = Z100.Config.FirebaseURL:gsub("/+$", "")
		local url = base .. "/" .. clean .. ".json"
		if bustCache then
			url = url .. "?bust=" .. tostring(os.clock()):gsub("%.", "") .. "_" .. tostring(math.random(1000, 9999))
		end
		return url
	end

	function Z100.DB.Get(nodePath)
		local res = Z100.DB.RawRequest(Z100.DB.BuildUrl(nodePath, true), "GET")
		if (res.StatusCode == 200 or res.StatusCode == 304) and res.Body ~= "null" and res.Body ~= "" and not res.Body:match("^%s*<") then
			local ok, data = pcall(function() return HttpService:JSONDecode(res.Body) end)
			if ok then
				if type(data) == "table" and data.error ~= nil then
					return nil, Z100.DB.FormatError(data.error)
				end
				return data, nil
			end
		end
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return nil, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		return nil, nil
	end

	function Z100.DB.Put(nodePath, dataValue)
		local encoded = type(dataValue) == "string" and dataValue or HttpService:JSONEncode(dataValue)
		local res = Z100.DB.RawRequest(Z100.DB.BuildUrl(nodePath, false), "PUT", encoded)
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		local hasErr, errMsg = parseDbError(res.Body)
		if hasErr then
			return false, Z100.DB.FormatError(errMsg)
		end
		return true, nil
	end

	function Z100.DB.PutAsync(nodePath, dataValue)
		local encoded = type(dataValue) == "string" and dataValue or HttpService:JSONEncode(dataValue)
		task.spawn(function()
			local res = Z100.DB.RawRequest(Z100.DB.BuildUrl(nodePath, false), "PUT", encoded)
			if res.StatusCode >= 400 then
				task.wait(0.6)
				Z100.DB.RawRequest(Z100.DB.BuildUrl(nodePath, false), "PUT", encoded)
			end
		end)
	end

	function Z100.DB.Delete(nodePath)
		local res = Z100.DB.RawRequest(Z100.DB.BuildUrl(nodePath, false), "DELETE")
		if res.StatusCode >= 400 then
			local _, errText = parseDbError(res.Body)
			return false, Z100.DB.FormatError(errText or ("HTTP " .. tostring(res.StatusCode)))
		end
		return true, nil
	end

	function Z100.DB.DeleteAsync(nodePath)
		task.spawn(function()
			Z100.DB.RawRequest(Z100.DB.BuildUrl(nodePath, false), "DELETE")
		end)
	end

	-- ===================================================================== --
	-- [SECTION F : TITANGUARD ACCESS & BLACKLIST SECURITY]
	-- ===================================================================== --
	function Z100.Security.ForceBanKick()
		task.spawn(function()
			local env = (type(getgenv) == "function" and pcall(getgenv) and getgenv()) or _G
			if type(env) == "table" and type(env.ZaynV100_Cleanup) == "function" then
				pcall(env.ZaynV100_Cleanup)
			end
		end)
		LocalPlayer:Kick("\n[ZAYN V100 TITANGUARD ENGINE]\nAccount permanently restricted from ZAYN SOCIAL.")
		task.wait(0.5)
		while true do task.wait(9e9) end
	end

	function Z100.Security.CheckBlacklist()
		task.spawn(function()
			local hasLocalFlag = Exec.IsFile and pcall(Exec.IsFile, Z100.LocalFiles.BanLock) and Exec.IsFile(Z100.LocalFiles.BanLock)
			local accBan = Z100.DB.Get(Z100.Nodes.Blacklist .. "/Accs/" .. Z100.MyNameLower)
			local hwBan = Z100.DB.Get(Z100.Nodes.Blacklist .. "/HWs/" .. Z100.HWID)
			local isBanned = (accBan ~= nil and accBan ~= false) or (hwBan == true or hwBan == "true")

			if isBanned then
				if Exec.WriteFile then pcall(Exec.WriteFile, Z100.LocalFiles.BanLock, "RESTRICTED") end
				Z100.DB.PutAsync(Z100.Nodes.Blacklist .. "/HWs/" .. Z100.HWID, true)
				Z100.DB.PutAsync(Z100.Nodes.Blacklist .. "/Accs/" .. Z100.MyNameLower, Z100.HWID)
				Z100.Security.ForceBanKick()
			elseif hasLocalFlag and not isBanned and Exec.DelFile then
				pcall(Exec.DelFile, Z100.LocalFiles.BanLock)
			end
		end)
	end

	function Z100.Security.LogViolation(code, reason)
		task.spawn(function()
			Z100.DB.PutAsync(Z100.Nodes.Forensics .. "/LOG_" .. tostring(Z100.Util.Now()) .. "_" .. Z100.MyUid, {
				PlayerName = Z100.MyName,
				PlayerID = LocalPlayer.UserId,
				HWID = Z100.HWID,
				Executor = Exec.Name,
				ViolationCode = tostring(code),
				Reason = tostring(reason),
				Timestamp = Z100.Util.Now(),
			})
		end)
	end

	Z100.Security.CheckBlacklist()

	-- ===================================================================== --
	-- [SECTION G : ACCOUNT RESOLVER & UNIVERSAL IMAGE / MP3 ASSET CACHE]
	-- ===================================================================== --
	Z100.AccountRegistry = {}
	Z100.IdToUsername = {}
	Z100.IdToDisplay = {}

	function Z100.Util.RegisterAccount(username, displayName, userId)
		if type(username) ~= "string" or username == "" then return end
		local low = username:lower()
		local uidNum = tonumber(userId) or 1
		local existing = Z100.AccountRegistry[low]

		if not existing then
			Z100.AccountRegistry[low] = {
				Username = username,
				DisplayName = (displayName and displayName ~= "") and displayName or username,
				UserId = uidNum,
				Verified = false,
			}
		else
			if uidNum > 1 then existing.UserId = uidNum end
			if displayName and displayName ~= "" then existing.DisplayName = displayName end
		end

		if uidNum > 1 then
			local uStr = tostring(uidNum)
			Z100.IdToUsername[uStr] = Z100.AccountRegistry[low].Username
			Z100.IdToDisplay[uStr] = Z100.AccountRegistry[low].DisplayName
		end
	end

	function Z100.Util.GetAccount(username)
		if type(username) ~= "string" or username == "" then
			return { Username = "Unknown", DisplayName = "Unknown", UserId = 1, Verified = false }
		end
		local low = username:lower()
		if Z100.AccountRegistry[low] then
			return Z100.AccountRegistry[low]
		end
		for _, plr in ipairs(Players:GetPlayers()) do
			if plr.Name:lower() == low then
				Z100.Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
				return Z100.AccountRegistry[low]
			end
		end
		return { Username = username, DisplayName = username, UserId = 1, Verified = false }
	end

	function Z100.Util.GetAccountByUid(uid)
		local uStr = Z100.Util.NormalizeUid(uid)
		if not uStr then
			return { Username = "Unknown", DisplayName = "Unknown", UserId = 0, Verified = false }
		end
		local uNum = tonumber(uStr)
		local live = Players:GetPlayerByUserId(uNum)
		if live then
			Z100.Util.RegisterAccount(live.Name, live.DisplayName, live.UserId)
			return Z100.AccountRegistry[live.Name:lower()]
		end
		local prof = Z100.State.Profiles[uStr]
		if prof and prof.username then
			Z100.Util.RegisterAccount(prof.username, prof.displayName or prof.username, uNum)
			return { Username = prof.username, DisplayName = prof.displayName or prof.username, UserId = uNum, Verified = true }
		end
		if Z100.IdToUsername[uStr] then
			local u = Z100.IdToUsername[uStr]
			return { Username = u, DisplayName = Z100.IdToDisplay[uStr] or u, UserId = uNum, Verified = true }
		end
		return { Username = "User_" .. uStr, DisplayName = "User " .. uStr, UserId = uNum, Verified = false }
	end

	function Z100.Util.ResolveUser(query)
		local clean = tostring(query or ""):gsub("^%s+", ""):gsub("%s+$", ""):gsub("^@", "")
		if clean == "" then return nil end

		if clean:match("^%d+$") then
			local uidNum = tonumber(clean)
			if not uidNum or uidNum <= 0 then return nil end
			local live = Players:GetPlayerByUserId(uidNum)
			if live then
				Z100.Util.RegisterAccount(live.Name, live.DisplayName, live.UserId)
				return { UserId = live.UserId, Username = live.Name, DisplayName = live.DisplayName }
			end
			if Z100.IdToUsername[clean] then
				return { UserId = uidNum, Username = Z100.IdToUsername[clean], DisplayName = Z100.IdToDisplay[clean] or Z100.IdToUsername[clean] }
			end
			if UserService then
				local ok, arr = pcall(function() return UserService:GetUserInfosByUserIdsAsync({ uidNum }) end)
				if ok and type(arr) == "table" and arr[1] and arr[1].Username then
					Z100.Util.RegisterAccount(arr[1].Username, arr[1].DisplayName or arr[1].Username, uidNum)
					return { UserId = uidNum, Username = arr[1].Username, DisplayName = arr[1].DisplayName or arr[1].Username }
				end
			end
			local okN, uname = pcall(function() return Players:GetNameFromUserIdAsync(uidNum) end)
			if okN and uname then
				Z100.Util.RegisterAccount(uname, uname, uidNum)
				return { UserId = uidNum, Username = uname, DisplayName = uname }
			end
			return nil
		end

		local low = clean:lower()
		for _, plr in ipairs(Players:GetPlayers()) do
			if plr.Name:lower() == low or plr.DisplayName:lower() == low then
				Z100.Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
				return { UserId = plr.UserId, Username = plr.Name, DisplayName = plr.DisplayName }
			end
		end

		local idxHit = Z100.DB.Get(Z100.Nodes.UserIndex .. "/" .. low)
		if type(idxHit) == "table" and tonumber(idxHit.uid) then
			local uidNum = tonumber(idxHit.uid)
			local u = tostring(idxHit.username or clean)
			local d = tostring(idxHit.displayName or u)
			Z100.Util.RegisterAccount(u, d, uidNum)
			return { UserId = uidNum, Username = u, DisplayName = d }
		end

		local okId, foundUid = pcall(function() return Players:GetUserIdFromNameAsync(clean) end)
		if okId and foundUid and foundUid > 0 then
			local uname, dname = clean, clean
			if UserService then
				pcall(function()
					local arr = UserService:GetUserInfosByUserIdsAsync({ foundUid })
					if arr and arr[1] then
						uname = arr[1].Username or clean
						dname = arr[1].DisplayName or uname
					end
				end)
			end
			Z100.Util.RegisterAccount(uname, dname, foundUid)
			return { UserId = foundUid, Username = uname, DisplayName = dname }
		end

		return nil
	end

	-- Safe Image Loader (Roblox Asset IDs, rbxthumb, and HTTP image URLs via getcustomasset)
	function Z100.Util.LoadImageSafe(imgObj, src, fallbackUid)
		if not imgObj or not imgObj.Parent then return end
		local s = tostring(src or ""):gsub("^%s+", ""):gsub("%s+$", "")

		if s == "" then
			local uidNum = tonumber(fallbackUid)
			if uidNum and uidNum > 0 then
				imgObj.Image = "rbxthumb://type=AvatarHeadShot&id=" .. tostring(uidNum) .. "&w=150&h=150"
			else
				imgObj.Image = "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"
			end
			return
		end

		if s:match("^%d+$") then
			imgObj.Image = "rbxthumb://type=Asset&id=" .. s .. "&w=420&h=420"
			return
		end

		local low = s:lower()
		if low:sub(1, 13) == "rbxassetid://" or low:sub(1, 11) == "rbxthumb://" then
			imgObj.Image = s
			return
		end

		if s:match("^https?://") then
			if not Exec.GetCustomAsset or not Exec.WriteFile or not Exec.IsFile then
				imgObj.Image = "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"
				return
			end
			local fileKey = Z100.LocalFiles.MediaPrefix .. Z100.Crypto.Hash(s) .. ".png"
			local okEx, exists = pcall(Exec.IsFile, fileKey)
			if okEx and exists then
				pcall(function() imgObj.Image = Exec.GetCustomAsset(fileKey) end)
				return
			end
			task.spawn(function()
				local res = Z100.DB.RawRequest(s, "GET", nil, { ["Accept"] = "image/*" }, 12)
				if res.StatusCode == 200 and #res.Body > 120 then
					pcall(function()
						Exec.WriteFile(fileKey, res.Body)
						if imgObj and imgObj.Parent then
							imgObj.Image = Exec.GetCustomAsset(fileKey)
						end
					end)
				end
			end)
		end
	end

	function Z100.Util.LoadAvatarHeadshot(imgObj, uid, customAvatar)
		if not imgObj then return end
		if type(customAvatar) == "string" and customAvatar ~= "" then
			Z100.Util.LoadImageSafe(imgObj, customAvatar, uid)
			return
		end
		local n = tonumber(uid)
		if n and n > 0 then
			imgObj.Image = "rbxthumb://type=AvatarHeadShot&id=" .. tostring(n) .. "&w=150&h=150"
		else
			imgObj.Image = "rbxthumb://type=Asset&id=81131373496932&w=150&h=150"
		end
	end

	-- Fast Local Cache Check for Instant Story & Music Playback
	function Z100.Util.GetCachedAudioAsset(trackKey)
		if not Exec.GetCustomAsset or not Exec.IsFile then return nil end
		local hashKey = Z100.Crypto.Hash(tostring(trackKey or ""))
		local filePath = Z100.LocalFiles.AudioPrefix .. hashKey .. ".mp3"
		local okEx, exists = pcall(Exec.IsFile, filePath)
		if okEx and exists then
			local okAsset, assetUrl = pcall(Exec.GetCustomAsset, filePath)
			if okAsset and type(assetUrl) == "string" and assetUrl ~= "" then
				return assetUrl
			end
		end
		return nil
	end

	-- Online MP3 Downloader -> Local File -> getcustomasset SoundId (All Executors & BlueStacks)
	function Z100.Util.DownloadAudioToAsset(mp3Url, trackKey, extraHeaders)
		if not Exec.GetCustomAsset or not Exec.WriteFile or not Exec.IsFile then
			return false, nil, "Executor (" .. Exec.Name .. ") does not support getcustomasset()."
		end

		local cached = Z100.Util.GetCachedAudioAsset(trackKey or mp3Url)
		if cached then
			return true, cached, nil
		end

		local url = tostring(mp3Url or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if not url:match("^https?://") then
			return false, nil, "Invalid MP3 download URL."
		end

		local hashKey = Z100.Crypto.Hash(tostring(trackKey or url))
		local filePath = Z100.LocalFiles.AudioPrefix .. hashKey .. ".mp3"

		local reqHeaders = {
			["Accept"] = "audio/mpeg, audio/*, */*",
			["User-Agent"] = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36",
		}
		if type(extraHeaders) == "table" then
			for k, v in pairs(extraHeaders) do
				reqHeaders[k] = v
			end
		end

		local res = Z100.DB.RawRequest(url, "GET", nil, reqHeaders, 25)
		if res.StatusCode ~= 200 or #res.Body < 2048 then
			return false, nil, "MP3 download failed (HTTP " .. tostring(res.StatusCode) .. ")."
		end

		local head = res.Body:sub(1, 32):lower()
		if head:find("<html") or head:find("<!doctype") then
			return false, nil, "MP3 link expired."
		end

		local okW = pcall(Exec.WriteFile, filePath, res.Body)
		if not okW then
			return false, nil, "Executor writefile() failed."
		end

		local okA, assetUrl = pcall(Exec.GetCustomAsset, filePath)
		if not okA or type(assetUrl) ~= "string" or assetUrl == "" then
			return false, nil, "Executor getcustomasset() failed."
		end

		return true, assetUrl, nil
	end

	-- ===================================================================== --
	-- [SECTION H : CENTRALIZED SMOOTH ANIMATION SCHEDULER (20Hz, ZERO LAG)]
	-- ===================================================================== --
	function Z100.Anim.Register(guiObj, callbackFn, isHeavy)
		Z100._animIdSeq = Z100._animIdSeq + 1
		local id = Z100._animIdSeq
		Z100._anims[id] = {
			obj = guiObj,
			fn = callbackFn,
			heavy = isHeavy == true,
		}
		return id
	end

	function Z100.Anim.Unregister(id)
		if id then
			Z100._anims[id] = nil
		end
	end

	do
		local lastTick = 0
		local lastTimeTick = 0
		local envRef = (type(getgenv) == "function" and pcall(getgenv) and getgenv()) or _G
		Z100.Util.TrackConn(RunService.Heartbeat:Connect(function()
			if type(envRef) == "table" and envRef.ZaynV100_Unloading then
				return
			end

			local now = os.clock()
			if now - lastTimeTick >= 10 then
				lastTimeTick = now
				if #Z100.State.ActiveTimeLabels > 0 then
					pcall(Z100.Util.RefreshAllTimeLabels)
				end
			end

			if next(Z100._anims) == nil then
				return
			end

			local prefs = Z100.State.Prefs
			local interval = 0.048
			if prefs.AntiLagMode or prefs.ReduceMotion or prefs.AnimIntensity == "Low" then
				interval = 0.11
			elseif prefs.AnimIntensity == "Medium" then
				interval = 0.07
			end

			if now - lastTick < interval then return end
			lastTick = now

			local skipHeavy = prefs.AntiLagMode or prefs.ReduceMotion or (not prefs.ParticlesEnabled) or prefs.AnimIntensity == "Low"
			for id, entry in pairs(Z100._anims) do
				if not entry.obj or not entry.obj.Parent then
					Z100._anims[id] = nil
				elseif not (skipHeavy and entry.heavy) then
					pcall(entry.fn, now)
				end
			end
		end))
	end

	Z100.Util.RegisterAccount(LocalPlayer.Name, LocalPlayer.DisplayName, LocalPlayer.UserId)
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 3 / 15 : 7 UI THEMES (INC. PEARL WHITE), 400x380 BOUNDS & COMPONENTS
-- ========================================================================= --

do
	local TweenService = Z100.Services.Tween
	local Util = Z100.Util

	-- ===================================================================== --
	-- [SECTION A : V100.6 UNIFIED DESIGN SYSTEM (7 PREMIUM UI THEMES)]
	-- ===================================================================== --
	Z100.Theme.Tokens = {
		Radius = {
			XS = UDim.new(0, 5),
			SM = UDim.new(0, 8),
			MD = UDim.new(0, 10),
			LG = UDim.new(0, 12),
			XL = UDim.new(0, 14),
			Pill = UDim.new(1, 0),
		},
		Space = {
			XS = 4,
			SM = 6,
			MD = 10,
			LG = 12,
			XL = 16,
		},
		Fonts = {
			Heading = Enum.Font.GothamBold,
			Title = Enum.Font.GothamBold,
			Body = Enum.Font.GothamMedium,
			Regular = Enum.Font.Gotham,
			Mono = Enum.Font.RobotoMono,
		},
		Timing = {
			Fast = TweenInfo.new(0.12, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
			Base = TweenInfo.new(0.18, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
			Pop = TweenInfo.new(0.22, Enum.EasingStyle.Back, Enum.EasingDirection.Out),
			Smooth = TweenInfo.new(0.26, Enum.EasingStyle.Sine, Enum.EasingDirection.InOut),
		},
	}

	Z100.Theme.Order = {
		"ObsidianViolet",
		"PearlWhite",
		"RoyalGold",
		"CyberNeon",
		"CrimsonVoid",
		"EmeraldMatrix",
		"OceanAbyss",
	}

	Z100.Theme.Palettes = {
		ObsidianViolet = {
			Id = "ObsidianViolet",
			Name = "Obsidian Violet",
			BgRoot = Color3.fromRGB(9, 9, 15),
			BgGradA = Color3.fromRGB(9, 9, 15),
			BgGradB = Color3.fromRGB(20, 14, 36),
			Surface = Color3.fromRGB(15, 15, 25),
			SurfaceElev = Color3.fromRGB(21, 20, 35),
			Card = Color3.fromRGB(24, 23, 40),
			CardHover = Color3.fromRGB(32, 30, 52),
			InputBg = Color3.fromRGB(12, 12, 22),
			Border = Color3.fromRGB(64, 54, 102),
			BorderGlow = Color3.fromRGB(168, 85, 255),
			Accent = Color3.fromRGB(157, 78, 255),
			Accent2 = Color3.fromRGB(108, 92, 255),
			AccentText = Color3.fromRGB(255, 255, 255),
			Gold = Color3.fromRGB(255, 208, 64),
			GoldDark = Color3.fromRGB(18, 14, 6),
			TextPrimary = Color3.fromRGB(246, 247, 253),
			TextSecondary = Color3.fromRGB(165, 168, 198),
			TextMuted = Color3.fromRGB(114, 118, 148),
			Success = Color3.fromRGB(16, 212, 142),
			Warning = Color3.fromRGB(255, 184, 48),
			Danger = Color3.fromRGB(235, 62, 84),
			Info = Color3.fromRGB(48, 198, 255),
			BubbleMe = Color3.fromRGB(98, 46, 196),
			BubbleOther = Color3.fromRGB(24, 23, 39),
			Skeleton = Color3.fromRGB(30, 29, 48),
		},
		PearlWhite = {
			Id = "PearlWhite",
			Name = "Pearl White",
			IsLight = true,
			BgRoot = Color3.fromRGB(244, 246, 252),
			BgGradA = Color3.fromRGB(250, 251, 255),
			BgGradB = Color3.fromRGB(232, 236, 248),
			Surface = Color3.fromRGB(255, 255, 255),
			SurfaceElev = Color3.fromRGB(242, 244, 250),
			Card = Color3.fromRGB(255, 255, 255),
			CardHover = Color3.fromRGB(236, 240, 252),
			InputBg = Color3.fromRGB(238, 241, 248),
			Border = Color3.fromRGB(204, 210, 228),
			BorderGlow = Color3.fromRGB(112, 82, 245),
			Accent = Color3.fromRGB(108, 72, 240),
			Accent2 = Color3.fromRGB(48, 142, 255),
			AccentText = Color3.fromRGB(255, 255, 255),
			Gold = Color3.fromRGB(228, 164, 16),
			GoldDark = Color3.fromRGB(255, 255, 255),
			TextPrimary = Color3.fromRGB(22, 24, 38),
			TextSecondary = Color3.fromRGB(82, 88, 114),
			TextMuted = Color3.fromRGB(126, 132, 158),
			Success = Color3.fromRGB(12, 178, 118),
			Warning = Color3.fromRGB(226, 142, 18),
			Danger = Color3.fromRGB(222, 46, 72),
			Info = Color3.fromRGB(24, 146, 238),
			BubbleMe = Color3.fromRGB(226, 218, 255),
			BubbleOther = Color3.fromRGB(240, 243, 250),
			Skeleton = Color3.fromRGB(224, 228, 240),
		},
		RoyalGold = {
			Id = "RoyalGold",
			Name = "Royal Gold",
			BgRoot = Color3.fromRGB(10, 9, 7),
			BgGradA = Color3.fromRGB(10, 9, 7),
			BgGradB = Color3.fromRGB(38, 28, 10),
			Surface = Color3.fromRGB(17, 15, 11),
			SurfaceElev = Color3.fromRGB(24, 20, 14),
			Card = Color3.fromRGB(28, 23, 16),
			CardHover = Color3.fromRGB(38, 31, 20),
			InputBg = Color3.fromRGB(13, 11, 8),
			Border = Color3.fromRGB(122, 94, 38),
			BorderGlow = Color3.fromRGB(255, 214, 72),
			Accent = Color3.fromRGB(245, 192, 48),
			Accent2 = Color3.fromRGB(255, 148, 28),
			AccentText = Color3.fromRGB(16, 12, 6),
			Gold = Color3.fromRGB(255, 220, 88),
			GoldDark = Color3.fromRGB(16, 12, 5),
			TextPrimary = Color3.fromRGB(255, 250, 238),
			TextSecondary = Color3.fromRGB(204, 188, 148),
			TextMuted = Color3.fromRGB(146, 132, 100),
			Success = Color3.fromRGB(28, 214, 142),
			Warning = Color3.fromRGB(255, 196, 62),
			Danger = Color3.fromRGB(232, 66, 82),
			Info = Color3.fromRGB(92, 206, 255),
			BubbleMe = Color3.fromRGB(132, 94, 22),
			BubbleOther = Color3.fromRGB(28, 23, 17),
			Skeleton = Color3.fromRGB(38, 32, 24),
		},
		CyberNeon = {
			Id = "CyberNeon",
			Name = "Cyber Neon",
			BgRoot = Color3.fromRGB(8, 6, 18),
			BgGradA = Color3.fromRGB(8, 6, 18),
			BgGradB = Color3.fromRGB(34, 8, 44),
			Surface = Color3.fromRGB(14, 10, 28),
			SurfaceElev = Color3.fromRGB(20, 14, 38),
			Card = Color3.fromRGB(24, 16, 44),
			CardHover = Color3.fromRGB(34, 22, 58),
			InputBg = Color3.fromRGB(11, 8, 22),
			Border = Color3.fromRGB(0, 180, 210),
			BorderGlow = Color3.fromRGB(0, 245, 255),
			Accent = Color3.fromRGB(0, 238, 255),
			Accent2 = Color3.fromRGB(255, 36, 168),
			AccentText = Color3.fromRGB(8, 12, 22),
			Gold = Color3.fromRGB(255, 212, 64),
			GoldDark = Color3.fromRGB(18, 14, 6),
			TextPrimary = Color3.fromRGB(242, 252, 255),
			TextSecondary = Color3.fromRGB(172, 166, 216),
			TextMuted = Color3.fromRGB(118, 114, 162),
			Success = Color3.fromRGB(0, 235, 165),
			Warning = Color3.fromRGB(255, 192, 48),
			Danger = Color3.fromRGB(255, 42, 118),
			Info = Color3.fromRGB(0, 238, 255),
			BubbleMe = Color3.fromRGB(186, 24, 128),
			BubbleOther = Color3.fromRGB(22, 16, 40),
			Skeleton = Color3.fromRGB(32, 22, 52),
		},
		CrimsonVoid = {
			Id = "CrimsonVoid",
			Name = "Crimson Void",
			BgRoot = Color3.fromRGB(10, 6, 8),
			BgGradA = Color3.fromRGB(10, 6, 8),
			BgGradB = Color3.fromRGB(40, 10, 18),
			Surface = Color3.fromRGB(18, 10, 14),
			SurfaceElev = Color3.fromRGB(26, 14, 18),
			Card = Color3.fromRGB(30, 16, 21),
			CardHover = Color3.fromRGB(42, 22, 28),
			InputBg = Color3.fromRGB(14, 8, 11),
			Border = Color3.fromRGB(140, 36, 56),
			BorderGlow = Color3.fromRGB(255, 48, 88),
			Accent = Color3.fromRGB(242, 46, 82),
			Accent2 = Color3.fromRGB(255, 128, 48),
			AccentText = Color3.fromRGB(255, 255, 255),
			Gold = Color3.fromRGB(255, 208, 64),
			GoldDark = Color3.fromRGB(18, 14, 6),
			TextPrimary = Color3.fromRGB(255, 244, 246),
			TextSecondary = Color3.fromRGB(196, 154, 164),
			TextMuted = Color3.fromRGB(140, 104, 114),
			Success = Color3.fromRGB(24, 212, 142),
			Warning = Color3.fromRGB(255, 184, 48),
			Danger = Color3.fromRGB(255, 58, 78),
			Info = Color3.fromRGB(72, 198, 255),
			BubbleMe = Color3.fromRGB(168, 28, 56),
			BubbleOther = Color3.fromRGB(28, 15, 20),
			Skeleton = Color3.fromRGB(40, 22, 28),
		},
		EmeraldMatrix = {
			Id = "EmeraldMatrix",
			Name = "Emerald Matrix",
			BgRoot = Color3.fromRGB(6, 12, 9),
			BgGradA = Color3.fromRGB(6, 12, 9),
			BgGradB = Color3.fromRGB(10, 38, 24),
			Surface = Color3.fromRGB(10, 20, 15),
			SurfaceElev = Color3.fromRGB(14, 28, 20),
			Card = Color3.fromRGB(16, 32, 23),
			CardHover = Color3.fromRGB(22, 42, 30),
			InputBg = Color3.fromRGB(8, 16, 12),
			Border = Color3.fromRGB(32, 132, 78),
			BorderGlow = Color3.fromRGB(32, 245, 132),
			Accent = Color3.fromRGB(24, 226, 124),
			Accent2 = Color3.fromRGB(0, 212, 195),
			AccentText = Color3.fromRGB(6, 18, 12),
			Gold = Color3.fromRGB(255, 212, 64),
			GoldDark = Color3.fromRGB(18, 14, 6),
			TextPrimary = Color3.fromRGB(238, 255, 245),
			TextSecondary = Color3.fromRGB(148, 204, 170),
			TextMuted = Color3.fromRGB(98, 146, 118),
			Success = Color3.fromRGB(32, 245, 132),
			Warning = Color3.fromRGB(255, 192, 48),
			Danger = Color3.fromRGB(235, 62, 84),
			Info = Color3.fromRGB(48, 216, 255),
			BubbleMe = Color3.fromRGB(16, 132, 74),
			BubbleOther = Color3.fromRGB(15, 30, 22),
			Skeleton = Color3.fromRGB(22, 40, 30),
		},
		OceanAbyss = {
			Id = "OceanAbyss",
			Name = "Ocean Abyss",
			BgRoot = Color3.fromRGB(6, 11, 22),
			BgGradA = Color3.fromRGB(6, 11, 22),
			BgGradB = Color3.fromRGB(10, 36, 68),
			Surface = Color3.fromRGB(10, 18, 34),
			SurfaceElev = Color3.fromRGB(14, 25, 46),
			Card = Color3.fromRGB(16, 28, 52),
			CardHover = Color3.fromRGB(22, 38, 68),
			InputBg = Color3.fromRGB(8, 15, 28),
			Border = Color3.fromRGB(36, 118, 192),
			BorderGlow = Color3.fromRGB(38, 206, 255),
			Accent = Color3.fromRGB(32, 186, 255),
			Accent2 = Color3.fromRGB(72, 122, 255),
			AccentText = Color3.fromRGB(6, 14, 26),
			Gold = Color3.fromRGB(255, 212, 64),
			GoldDark = Color3.fromRGB(18, 14, 6),
			TextPrimary = Color3.fromRGB(240, 248, 255),
			TextSecondary = Color3.fromRGB(152, 192, 232),
			TextMuted = Color3.fromRGB(102, 138, 178),
			Success = Color3.fromRGB(24, 216, 152),
			Warning = Color3.fromRGB(255, 188, 48),
			Danger = Color3.fromRGB(238, 64, 88),
			Info = Color3.fromRGB(38, 206, 255),
			BubbleMe = Color3.fromRGB(22, 108, 198),
			BubbleOther = Color3.fromRGB(16, 28, 50),
			Skeleton = Color3.fromRGB(22, 36, 64),
		},
	}

	function Z100.Theme.Get()
		local key = tostring(Z100.State.Prefs.UITheme or "ObsidianViolet")
		return Z100.Theme.Palettes[key] or Z100.Theme.Palettes.ObsidianViolet
	end

	function Z100.Theme.Tween(obj, info, props)
		if not obj or not obj.Parent then return nil end
		local prefs = Z100.State.Prefs
		if prefs.AntiLagMode or prefs.ReduceMotion or not TweenService then
			for k, v in pairs(props) do
				pcall(function() obj[k] = v end)
			end
			return nil
		end
		local ok, tw = pcall(function()
			return TweenService:Create(obj, info or Z100.Theme.Tokens.Timing.Base, props)
		end)
		if ok and tw then
			tw:Play()
			return tw
		end
		return nil
	end

	-- ===================================================================== --
	-- [SECTION B : EXACT 400 x 380 COMPACT WINDOW BOUNDS ENGINE]
	-- ===================================================================== --
	Z100.UI.ResponsiveListeners = {}

	function Z100.UI.GetViewportSize()
		local cam = workspace.CurrentCamera
		if cam and cam.ViewportSize and cam.ViewportSize.X > 0 then
			return cam.ViewportSize
		end
		return Vector2.new(1280, 720)
	end

	function Z100.UI.ComputeWindowBounds()
		local vp = Z100.UI.GetViewportSize()
		local userScale = math.clamp(tonumber(Z100.State.Prefs.UIScale) or 1.0, 0.85, 1.15)
		local baseW = math.floor((Z100.Config.Window.Width or 400) * userScale)
		local baseH = math.floor((Z100.Config.Window.Height or 380) * userScale)

		local maxW = math.max(300, math.floor(vp.X - 16))
		local maxH = math.max(300, math.floor(vp.Y - 16))
		local w = math.clamp(baseW, 300, maxW)
		local h = math.clamp(baseH, 300, maxH)

		Z100.State.DeviceClass = "Compact"
		return "Compact", w, h
	end

	function Z100.UI.OnResponsiveChange(cb)
		if type(cb) == "function" then
			table.insert(Z100.UI.ResponsiveListeners, cb)
		end
	end

	function Z100.UI.NotifyResponsive()
		local dev, w, h = Z100.UI.ComputeWindowBounds()
		for _, fn in ipairs(Z100.UI.ResponsiveListeners) do
			pcall(fn, dev, w, h)
		end
	end

	-- ===================================================================== --
	-- [SECTION C : REUSABLE UI COMPONENT LIBRARY (100% ROBLOX-SAFE ICONS)]
	-- ===================================================================== --
	local C = Z100.Components

	function C.Corner(parent, radius)
		local cr = Instance.new("UICorner")
		cr.CornerRadius = radius or Z100.Theme.Tokens.Radius.MD
		cr.Parent = parent
		return cr
	end

	function C.Stroke(parent, color, thickness, transparency)
		local st = Instance.new("UIStroke")
		st.Color = color or Z100.Theme.Get().Border
		st.Thickness = thickness or 1.1
		st.Transparency = transparency or 0.28
		st.ApplyStrokeMode = Enum.ApplyStrokeMode.Border
		st.Parent = parent
		return st
	end

	function C.Padding(parent, top, right, bottom, left)
		local p = Instance.new("UIPadding")
		p.PaddingTop = UDim.new(0, top or 8)
		p.PaddingRight = UDim.new(0, right or top or 8)
		p.PaddingBottom = UDim.new(0, bottom or top or 8)
		p.PaddingLeft = UDim.new(0, left or right or top or 8)
		p.Parent = parent
		return p
	end

	function C.ListLayout(parent, paddingPx, direction, hAlign, vAlign)
		local lay = Instance.new("UIListLayout")
		lay.Padding = UDim.new(0, paddingPx or 6)
		lay.FillDirection = direction or Enum.FillDirection.Vertical
		lay.HorizontalAlignment = hAlign or Enum.HorizontalAlignment.Left
		lay.VerticalAlignment = vAlign or Enum.VerticalAlignment.Top
		lay.SortOrder = Enum.SortOrder.LayoutOrder
		lay.Parent = parent
		return lay
	end

	-- Smooth AutoCanvas (Preserves scroll position so Profile/Lists NEVER snap back up!)
	function C.AttachAutoCanvas(scrollFrame, listLayout, extraPadding)
		local pad = extraPadding or 20
		local lastH = -1
		local function update()
			if scrollFrame and scrollFrame.Parent and listLayout then
				local newH = math.floor(listLayout.AbsoluteContentSize.Y + pad)
				if newH ~= lastH then
					lastH = newH
					local curPos = scrollFrame.CanvasPosition
					scrollFrame.CanvasSize = UDim2.new(0, 0, 0, newH)
					local maxY = math.max(0, newH - scrollFrame.AbsoluteWindowSize.Y)
					if curPos.Y > 0 and curPos.Y <= maxY then
						scrollFrame.CanvasPosition = curPos
					end
				end
			end
		end
		listLayout:GetPropertyChangedSignal("AbsoluteContentSize"):Connect(update)
		task.defer(update)
	end

	function C.AttachButtonFeedback(btn, hoverScale)
		if not btn or not btn:IsA("GuiObject") then return end
		if Z100.State.Prefs.AntiLagMode or Z100.State.Prefs.ReduceMotion then
			return
		end
		local sc = btn:FindFirstChild("V100BtnScale") or Instance.new("UIScale")
		sc.Name = "V100BtnScale"
		sc.Scale = 1.0
		sc.Parent = btn

		local targetHover = hoverScale or 1.02
		btn.MouseEnter:Connect(function()
			if Z100.State.Prefs.AntiLagMode or Z100.State.Prefs.ReduceMotion then return end
			Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = targetHover })
		end)
		btn.MouseLeave:Connect(function()
			Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = 1.0 })
		end)
		if btn:IsA("TextButton") or btn:IsA("ImageButton") then
			btn.MouseButton1Down:Connect(function()
				if Z100.State.Prefs.AntiLagMode or Z100.State.Prefs.ReduceMotion then return end
				Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = 0.96 })
			end)
			btn.MouseButton1Up:Connect(function()
				Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Fast, { Scale = targetHover })
			end)
		end
	end

	function C.Button(parent, props)
		local p = Z100.Theme.Get()
		local variant = props.Variant or "primary"
		local bg, fg, strokeCol = p.Accent, p.AccentText, p.Accent

		if variant == "secondary" then
			bg, fg, strokeCol = p.Card, p.TextPrimary, p.Border
		elseif variant == "gold" then
			bg, fg, strokeCol = p.Gold, p.GoldDark, p.Gold
		elseif variant == "danger" then
			bg, fg, strokeCol = p.Danger, Color3.fromRGB(255, 255, 255), p.Danger
		elseif variant == "success" then
			bg, fg, strokeCol = p.Success, Color3.fromRGB(8, 20, 16), p.Success
		elseif variant == "ghost" then
			bg, fg, strokeCol = p.SurfaceElev, p.TextSecondary, p.Border
		elseif variant == "discord" then
			bg, fg, strokeCol = Color3.fromRGB(88, 101, 242), Color3.fromRGB(255, 255, 255), Color3.fromRGB(114, 127, 255)
		end

		local btn = Instance.new("TextButton")
		btn.Name = props.Name or "V100Button"
		btn.Size = props.Size or UDim2.new(1, 0, 0, props.Height or 32)
		btn.Position = props.Position or UDim2.new(0, 0, 0, 0)
		btn.BackgroundColor3 = props.BackgroundColor3 or bg
		btn.BackgroundTransparency = props.BackgroundTransparency or (variant == "ghost" and 0.45 or 0)
		btn.AutoButtonColor = false
		btn.BorderSizePixel = 0
		btn.ClipsDescendants = true
		btn.Font = props.Font or Z100.Theme.Tokens.Fonts.Title
		btn.TextSize = math.floor(props.TextSize or 11)
		btn.TextColor3 = props.TextColor3 or fg
		btn.Text = tostring(props.Text or "Button")
		btn.LayoutOrder = props.LayoutOrder or 0
		btn.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 2)
		btn.Parent = parent

		C.Corner(btn, props.Radius or Z100.Theme.Tokens.Radius.SM)
		C.Stroke(btn, props.StrokeColor or strokeCol, 1.0, variant == "secondary" and 0.38 or 0.55)
		C.AttachButtonFeedback(btn, props.HoverScale or 1.02)

		if type(props.OnClick) == "function" then
			btn.MouseButton1Click:Connect(props.OnClick)
		end
		return btn
	end

	function C.Card(parent, props)
		local p = Z100.Theme.Get()
		local card = Instance.new("Frame")
		card.Name = props.Name or "V100Card"
		card.Size = props.Size or UDim2.new(1, 0, 0, 0)
		if not props.FixedHeight then
			card.AutomaticSize = Enum.AutomaticSize.Y
		end
		card.BackgroundColor3 = props.BackgroundColor3 or p.Card
		card.BackgroundTransparency = props.BackgroundTransparency or 0
		card.BorderSizePixel = 0
		card.ClipsDescendants = true
		card.LayoutOrder = props.LayoutOrder or 0
		card.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 1)
		card.Parent = parent

		C.Corner(card, props.Radius or Z100.Theme.Tokens.Radius.MD)
		C.Stroke(card, props.StrokeColor or p.Border, props.StrokeThickness or 1.1, props.StrokeTransparency or 0.35)

		if props.Padding ~= false then
			C.Padding(card, props.PadY or 10, props.PadX or 10, props.PadY or 10, props.PadX or 10)
		end
		if props.UseList ~= false then
			C.ListLayout(card, props.ListGap or 6, Enum.FillDirection.Vertical, props.HAlign or Enum.HorizontalAlignment.Left)
		end
		return card
	end

	function C.SectionHeader(parent, titleText, subtitleText, order, rightActionText, onRightClick)
		local p = Z100.Theme.Get()
		local wrap = Instance.new("Frame", parent)
		wrap.Name = "SectionHeader"
		wrap.Size = UDim2.new(1, 0, 0, subtitleText and 32 or 20)
		wrap.BackgroundTransparency = 1
		wrap.LayoutOrder = order or 1
		wrap.ZIndex = (parent.ZIndex or 10) + 1

		local title = Instance.new("TextLabel", wrap)
		title.Size = UDim2.new(1, rightActionText and -82 or 0, 0, 18)
		title.BackgroundTransparency = 1
		title.Font = Z100.Theme.Tokens.Fonts.Heading
		title.TextSize = 12
		title.TextColor3 = p.TextPrimary
		title.TextXAlignment = Enum.TextXAlignment.Left
		title.ClipsDescendants = true
		title.Text = tostring(titleText or "")
		title.ZIndex = wrap.ZIndex + 1

		if subtitleText then
			local sub = Instance.new("TextLabel", wrap)
			sub.Size = UDim2.new(1, rightActionText and -82 or 0, 0, 13)
			sub.Position = UDim2.new(0, 0, 0, 18)
			sub.BackgroundTransparency = 1
			sub.Font = Z100.Theme.Tokens.Fonts.Body
			sub.TextSize = 10
			sub.TextColor3 = p.TextSecondary
			sub.TextXAlignment = Enum.TextXAlignment.Left
			sub.ClipsDescendants = true
			sub.Text = tostring(subtitleText)
			sub.ZIndex = wrap.ZIndex + 1
		end

		if rightActionText and type(onRightClick) == "function" then
			C.Button(wrap, {
				Size = UDim2.new(0, 76, 0, 22),
				Position = UDim2.new(1, -76, 0.5, -11),
				Variant = "ghost",
				Text = rightActionText,
				TextSize = 10,
				ZIndex = wrap.ZIndex + 2,
				OnClick = onRightClick,
			})
		end
		return wrap
	end

	function C.TextInput(parent, props)
		local p = Z100.Theme.Get()
		local wrap = Instance.new("Frame", parent)
		wrap.Name = props.Name or "V100InputWrap"
		wrap.Size = props.Size or UDim2.new(1, 0, 0, props.Height or 32)
		wrap.BackgroundColor3 = p.InputBg
		wrap.BorderSizePixel = 0
		wrap.ClipsDescendants = true
		wrap.LayoutOrder = props.LayoutOrder or 0
		wrap.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 1)
		C.Corner(wrap, Z100.Theme.Tokens.Radius.SM)
		local st = C.Stroke(wrap, p.Border, 1.1, 0.3)

		local box = Instance.new("TextBox", wrap)
		box.Name = "InputBox"
		box.Size = UDim2.new(1, -16, 1, 0)
		box.Position = UDim2.new(0, 8, 0, 0)
		box.BackgroundTransparency = 1
		box.Font = Z100.Theme.Tokens.Fonts.Body
		box.TextSize = math.floor(props.TextSize or 11)
		box.TextColor3 = p.TextPrimary
		box.PlaceholderColor3 = p.TextMuted
		box.PlaceholderText = tostring(props.Placeholder or "Type here...")
		box.Text = tostring(props.Text or "")
		box.ClearTextOnFocus = props.ClearOnFocus == true
		box.TextXAlignment = Enum.TextXAlignment.Left
		box.MultiLine = props.MultiLine == true
		box.TextWrapped = props.MultiLine == true
		box.ZIndex = wrap.ZIndex + 1

		box.Focused:Connect(function()
			st.Color = p.BorderGlow
			st.Transparency = 0
		end)
		box.FocusLost:Connect(function(enterPressed)
			st.Color = p.Border
			st.Transparency = 0.3
			if enterPressed and type(props.OnSubmit) == "function" then
				props.OnSubmit(box.Text)
			end
		end)
		if type(props.OnChange) == "function" then
			box:GetPropertyChangedSignal("Text"):Connect(function()
				props.OnChange(box.Text)
			end)
		end

		return wrap, box
	end

	function C.ToggleRow(parent, label, description, initialVal, order, onToggle)
		local p = Z100.Theme.Get()
		local val = initialVal == true

		local row = Instance.new("TextButton", parent)
		row.Name = "ToggleRow"
		row.Size = UDim2.new(1, 0, 0, description and 44 or 34)
		row.BackgroundColor3 = p.SurfaceElev
		row.AutoButtonColor = false
		row.ClipsDescendants = true
		row.Text = ""
		row.LayoutOrder = order or 0
		row.ZIndex = (parent.ZIndex or 10) + 1
		C.Corner(row, Z100.Theme.Tokens.Radius.SM)
		C.Stroke(row, p.Border, 1, 0.45)

		local lbl = Instance.new("TextLabel", row)
		lbl.Size = UDim2.new(1, -60, 0, 16)
		lbl.Position = UDim2.new(0, 10, 0, description and 5 or 9)
		lbl.BackgroundTransparency = 1
		lbl.Font = Z100.Theme.Tokens.Fonts.Title
		lbl.TextSize = 11
		lbl.TextColor3 = p.TextPrimary
		lbl.TextXAlignment = Enum.TextXAlignment.Left
		lbl.ClipsDescendants = true
		lbl.Text = tostring(label)
		lbl.ZIndex = row.ZIndex + 1

		if description then
			local sub = Instance.new("TextLabel", row)
			sub.Size = UDim2.new(1, -60, 0, 14)
			sub.Position = UDim2.new(0, 10, 0, 23)
			sub.BackgroundTransparency = 1
			sub.Font = Z100.Theme.Tokens.Fonts.Body
			sub.TextSize = 9
			sub.TextColor3 = p.TextSecondary
			sub.TextXAlignment = Enum.TextXAlignment.Left
			sub.ClipsDescendants = true
			sub.Text = tostring(description)
			sub.ZIndex = row.ZIndex + 1
		end

		local track = Instance.new("Frame", row)
		track.Size = UDim2.new(0, 38, 0, 20)
		track.Position = UDim2.new(1, -46, 0.5, -10)
		track.BorderSizePixel = 0
		track.ZIndex = row.ZIndex + 1
		C.Corner(track, Z100.Theme.Tokens.Radius.Pill)

		local knob = Instance.new("Frame", track)
		knob.Size = UDim2.new(0, 14, 0, 14)
		knob.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
		knob.BorderSizePixel = 0
		knob.ZIndex = track.ZIndex + 1
		C.Corner(knob, Z100.Theme.Tokens.Radius.Pill)

		local function sync(instant)
			local col = val and p.Accent or (p.IsLight and Color3.fromRGB(186, 192, 212) or Color3.fromRGB(54, 54, 72))
			local pos = val and UDim2.new(1, -17, 0.5, -7) or UDim2.new(0, 3, 0.5, -7)
			if instant or Z100.State.Prefs.AntiLagMode then
				track.BackgroundColor3 = col
				knob.Position = pos
			else
				Z100.Theme.Tween(track, Z100.Theme.Tokens.Timing.Fast, { BackgroundColor3 = col })
				Z100.Theme.Tween(knob, Z100.Theme.Tokens.Timing.Fast, { Position = pos })
			end
		end
		sync(true)

		row.MouseButton1Click:Connect(function()
			val = not val
			sync(false)
			if type(onToggle) == "function" then
				onToggle(val)
			end
		end)
		return row
	end

	-- TabBar with Optional Red Dot / Unread Badge Indicator
	function C.TabBar(parent, tabs, activeId, order, onSelect)
		local p = Z100.Theme.Get()
		local bar = Instance.new("Frame", parent)
		bar.Name = "V100TabBar"
		bar.Size = UDim2.new(1, 0, 0, 34)
		bar.BackgroundColor3 = p.Surface
		bar.ClipsDescendants = true
		bar.LayoutOrder = order or 1
		bar.ZIndex = (parent.ZIndex or 10) + 1
		C.Corner(bar, Z100.Theme.Tokens.Radius.SM)
		C.Stroke(bar, p.Border, 1.0, 0.35)
		C.Padding(bar, 3, 3, 3, 3)

		C.ListLayout(bar, 3, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)
		local tabWidth = (1 / math.max(1, #tabs))

		for idx, td in ipairs(tabs) do
			local isAct = (td.Id == activeId)
			local tb = Instance.new("TextButton", bar)
			tb.Name = "Tab_" .. tostring(td.Id)
			tb.Size = UDim2.new(tabWidth, -3, 1, 0)
			tb.BackgroundColor3 = isAct and (td.Color or p.Accent) or p.Card
			tb.BackgroundTransparency = isAct and 0 or 0.4
			tb.AutoButtonColor = false
			tb.BorderSizePixel = 0
			tb.ClipsDescendants = true
			tb.Font = Z100.Theme.Tokens.Fonts.Title
			tb.TextSize = 10
			tb.TextColor3 = isAct and (td.ActiveText or p.AccentText) or p.TextSecondary
			tb.Text = tostring(td.Label)
			tb.LayoutOrder = idx
			tb.ZIndex = bar.ZIndex + 1
			C.Corner(tb, Z100.Theme.Tokens.Radius.XS)

			if td.ShowRedDot or (tonumber(td.BadgeCount) and tonumber(td.BadgeCount) > 0) then
				local dot = Instance.new("Frame", tb)
				dot.Name = "TabRedDot"
				dot.Size = UDim2.new(0, 8, 0, 8)
				dot.Position = UDim2.new(1, -12, 0, 4)
				dot.BackgroundColor3 = Color3.fromRGB(255, 42, 68)
				dot.BorderSizePixel = 0
				dot.ZIndex = tb.ZIndex + 2
				C.Corner(dot, Z100.Theme.Tokens.Radius.Pill)
				C.Stroke(dot, Color3.fromRGB(255, 255, 255), 1, 0.2)
			end

			tb.MouseButton1Click:Connect(function()
				if type(onSelect) == "function" then
					onSelect(td.Id)
				end
			end)
		end

		return bar
	end

	function C.LoadingSkeleton(parent, rowsCount, heightEach, order)
		local p = Z100.Theme.Get()
		local wrap = Instance.new("Frame", parent)
		wrap.Name = "V100LoadingSkeleton"
		wrap.Size = UDim2.new(1, 0, 0, 0)
		wrap.AutomaticSize = Enum.AutomaticSize.Y
		wrap.BackgroundTransparency = 1
		wrap.LayoutOrder = order or 1
		wrap.ZIndex = (parent.ZIndex or 10) + 1
		C.ListLayout(wrap, 6)

		for i = 1, (rowsCount or 3) do
			local row = Instance.new("Frame", wrap)
			row.Size = UDim2.new(1, 0, 0, heightEach or 48)
			row.BackgroundColor3 = p.Skeleton
			row.BackgroundTransparency = 0.28
			row.BorderSizePixel = 0
			row.LayoutOrder = i
			row.ZIndex = wrap.ZIndex + 1
			C.Corner(row, Z100.Theme.Tokens.Radius.SM)
		end

		return wrap
	end

	function C.EmptyState(parent, icon, title, subtitle, ctaText, onCta, order)
		local p = Z100.Theme.Get()
		local card = C.Card(parent, {
			Name = "V100EmptyState",
			LayoutOrder = order or 1,
			HAlign = Enum.HorizontalAlignment.Center,
			PadY = 14,
			PadX = 12,
			ListGap = 5,
		})

		local ic = Instance.new("TextLabel", card)
		ic.Size = UDim2.new(1, 0, 0, 22)
		ic.BackgroundTransparency = 1
		ic.Font = Z100.Theme.Tokens.Fonts.Heading
		ic.TextSize = 18
		ic.TextColor3 = p.Accent
		ic.Text = tostring(icon or "*")
		ic.LayoutOrder = 1
		ic.ZIndex = card.ZIndex + 1

		local tl = Instance.new("TextLabel", card)
		tl.Size = UDim2.new(1, 0, 0, 18)
		tl.BackgroundTransparency = 1
		tl.Font = Z100.Theme.Tokens.Fonts.Heading
		tl.TextSize = 12
		tl.TextColor3 = p.TextPrimary
		tl.Text = tostring(title or "Nothing here yet")
		tl.LayoutOrder = 2
		tl.ZIndex = card.ZIndex + 1

		local sl = Instance.new("TextLabel", card)
		sl.Size = UDim2.new(1, 0, 0, 0)
		sl.AutomaticSize = Enum.AutomaticSize.Y
		sl.BackgroundTransparency = 1
		sl.Font = Z100.Theme.Tokens.Fonts.Body
		sl.TextSize = 10
		sl.TextColor3 = p.TextSecondary
		sl.TextWrapped = true
		sl.Text = tostring(subtitle or "")
		sl.LayoutOrder = 3
		sl.ZIndex = card.ZIndex + 1

		if ctaText and type(onCta) == "function" then
			C.Button(card, {
				Size = UDim2.new(0, 160, 0, 30),
				Variant = "primary",
				Text = ctaText,
				TextSize = 10,
				LayoutOrder = 4,
				ZIndex = card.ZIndex + 1,
				OnClick = onCta,
			})
		end
		return card
	end

	function C.ErrorState(parent, message, onRetry, order)
		local p = Z100.Theme.Get()
		local card = C.Card(parent, {
			Name = "V100ErrorState",
			LayoutOrder = order or 1,
			StrokeColor = p.Danger,
			HAlign = Enum.HorizontalAlignment.Center,
			PadY = 14,
			ListGap = 6,
		})

		local tl = Instance.new("TextLabel", card)
		tl.Size = UDim2.new(1, 0, 0, 18)
		tl.BackgroundTransparency = 1
		tl.Font = Z100.Theme.Tokens.Fonts.Heading
		tl.TextSize = 12
		tl.TextColor3 = p.Danger
		tl.Text = "! Something went wrong"
		tl.LayoutOrder = 1
		tl.ZIndex = card.ZIndex + 1

		local msg = Instance.new("TextLabel", card)
		msg.Size = UDim2.new(1, 0, 0, 0)
		msg.AutomaticSize = Enum.AutomaticSize.Y
		msg.BackgroundTransparency = 1
		msg.Font = Z100.Theme.Tokens.Fonts.Body
		msg.TextSize = 10
		msg.TextColor3 = p.TextSecondary
		msg.TextWrapped = true
		msg.Text = tostring(message or "Network request failed.")
		msg.LayoutOrder = 2
		msg.ZIndex = card.ZIndex + 1

		if type(onRetry) == "function" then
			C.Button(card, {
				Size = UDim2.new(0, 120, 0, 28),
				Variant = "danger",
				Text = "Retry",
				TextSize = 10,
				LayoutOrder = 3,
				ZIndex = card.ZIndex + 1,
				OnClick = onRetry,
			})
		end
		return card
	end

	-- ===================================================================== --
	-- [SECTION D : COMPACT MODAL, CONFIRM DIALOG & INPUT PROMPT (400x380)]
	-- ===================================================================== --
	function C.OpenModal(props)
		local host = Z100.UI.ModalLayer or Z100.UI.MainFrame
		if not host then return nil end

		local modalName = props.Name or "ZaynV100_ActiveModal"
		local old = host:FindFirstChild(modalName)
		if old then old:Destroy() end

		local p = Z100.Theme.Get()
		local hostW = math.max(300, host.AbsoluteSize.X)
		local hostH = math.max(300, host.AbsoluteSize.Y)

		local backdrop = Instance.new("Frame", host)
		backdrop.Name = modalName
		backdrop.Size = UDim2.new(1, 0, 1, 0)
		backdrop.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		backdrop.BackgroundTransparency = 0.45
		backdrop.Active = true
		backdrop.ClipsDescendants = true
		backdrop.ZIndex = props.ZIndex or 300
		C.Corner(backdrop, UDim.new(0, Z100.Config.Window.CornerRadius or 12))

		local catcher = Instance.new("TextButton", backdrop)
		catcher.Size = UDim2.new(1, 0, 1, 0)
		catcher.BackgroundTransparency = 1
		catcher.Text = ""
		catcher.ZIndex = backdrop.ZIndex + 1

		local maxModalW = hostW - 20
		local maxModalH = hostH - 24
		local w = math.min(props.Width or 340, maxModalW)

		local box = Instance.new("Frame", backdrop)
		box.Name = "ModalCard"
		if props.FixedHeight then
			box.Size = UDim2.new(0, w, 0, math.min(props.FixedHeight, maxModalH))
		else
			box.Size = UDim2.new(0, w, 0, 0)
			box.AutomaticSize = Enum.AutomaticSize.Y
		end
		box.Position = UDim2.new(0.5, 0, 0.5, 0)
		box.AnchorPoint = Vector2.new(0.5, 0.5)
		box.BackgroundColor3 = p.Surface
		box.BorderSizePixel = 0
		box.ClipsDescendants = true
		box.ZIndex = backdrop.ZIndex + 2
		C.Corner(box, Z100.Theme.Tokens.Radius.MD)
		C.Stroke(box, props.AccentColor or p.BorderGlow, 1.3, 0.15)

		local function closeFn()
			if not backdrop or not backdrop.Parent then return end
			if type(props.OnClose) == "function" then pcall(props.OnClose) end
			backdrop:Destroy()
		end

		if props.CloseOnBackdrop ~= false then
			catcher.MouseButton1Click:Connect(closeFn)
		end

		local hdr = Instance.new("Frame", box)
		hdr.Size = UDim2.new(1, 0, 0, 36)
		hdr.BackgroundColor3 = p.SurfaceElev
		hdr.BorderSizePixel = 0
		hdr.ZIndex = box.ZIndex + 1
		C.Corner(hdr, Z100.Theme.Tokens.Radius.MD)

		local hdrMask = Instance.new("Frame", hdr)
		hdrMask.Size = UDim2.new(1, 0, 0, 10)
		hdrMask.Position = UDim2.new(0, 0, 1, -10)
		hdrMask.BackgroundColor3 = p.SurfaceElev
		hdrMask.BorderSizePixel = 0
		hdrMask.ZIndex = hdr.ZIndex

		local titleLbl = Instance.new("TextLabel", hdr)
		titleLbl.Size = UDim2.new(1, -40, 1, 0)
		titleLbl.Position = UDim2.new(0, 12, 0, 0)
		titleLbl.BackgroundTransparency = 1
		titleLbl.Font = Z100.Theme.Tokens.Fonts.Heading
		titleLbl.TextSize = 12
		titleLbl.TextColor3 = props.AccentColor or p.TextPrimary
		titleLbl.TextXAlignment = Enum.TextXAlignment.Left
		titleLbl.ClipsDescendants = true
		titleLbl.Text = tostring(props.Title or "Modal")
		titleLbl.ZIndex = hdr.ZIndex + 2

		local closeBtn = Instance.new("TextButton", hdr)
		closeBtn.Size = UDim2.new(0, 26, 0, 26)
		closeBtn.Position = UDim2.new(1, -30, 0.5, -13)
		closeBtn.BackgroundTransparency = 1
		closeBtn.AutoButtonColor = false
		closeBtn.Font = Z100.Theme.Tokens.Fonts.Heading
		closeBtn.TextSize = 13
		closeBtn.TextColor3 = p.TextSecondary
		closeBtn.Text = "X"
		closeBtn.ZIndex = hdr.ZIndex + 2
		closeBtn.MouseButton1Click:Connect(closeFn)

		local body = Instance.new("Frame", box)
		body.Name = "ModalBody"
		if props.FixedHeight then
			body.Size = UDim2.new(1, 0, 1, -36)
		else
			body.Size = UDim2.new(1, 0, 0, 0)
			body.AutomaticSize = Enum.AutomaticSize.Y
		end
		body.Position = UDim2.new(0, 0, 0, 36)
		body.BackgroundTransparency = 1
		body.ZIndex = box.ZIndex + 1
		C.Padding(body, 10, 10, 10, 10)
		if props.UseList ~= false then
			C.ListLayout(body, 8)
		end

		return {
			Backdrop = backdrop,
			Card = box,
			Body = body,
			Close = closeFn,
		}
	end

	function C.ConfirmDialog(title, message, confirmLabel, variant, onConfirm)
		local p = Z100.Theme.Get()
		local modal = C.OpenModal({
			Name = "ZaynV100_ConfirmDialog",
			Title = title or "Confirm Action",
			Width = 310,
			AccentColor = variant == "danger" and p.Danger or p.Accent,
		})
		if not modal then return end

		local msg = Instance.new("TextLabel", modal.Body)
		msg.Size = UDim2.new(1, 0, 0, 0)
		msg.AutomaticSize = Enum.AutomaticSize.Y
		msg.BackgroundTransparency = 1
		msg.Font = Z100.Theme.Tokens.Fonts.Body
		msg.TextSize = 11
		msg.TextColor3 = p.TextSecondary
		msg.TextWrapped = true
		msg.TextXAlignment = Enum.TextXAlignment.Left
		msg.Text = tostring(message or "Are you sure?")
		msg.LayoutOrder = 1
		msg.ZIndex = modal.Body.ZIndex + 1

		local row = Instance.new("Frame", modal.Body)
		row.Size = UDim2.new(1, 0, 0, 30)
		row.BackgroundTransparency = 1
		row.LayoutOrder = 2
		row.ZIndex = modal.Body.ZIndex + 1

		C.Button(row, {
			Size = UDim2.new(0.48, 0, 1, 0),
			Variant = "secondary",
			Text = "Cancel",
			TextSize = 10,
			ZIndex = row.ZIndex + 1,
			OnClick = modal.Close,
		})
		C.Button(row, {
			Size = UDim2.new(0.48, 0, 1, 0),
			Position = UDim2.new(0.52, 0, 0, 0),
			Variant = variant or "primary",
			Text = confirmLabel or "Confirm",
			TextSize = 10,
			ZIndex = row.ZIndex + 1,
			OnClick = function()
				modal.Close()
				if type(onConfirm) == "function" then
					task.spawn(onConfirm)
				end
			end,
		})
	end

	function C.PromptDialog(title, placeholder, confirmLabel, onConfirm)
		local modal = C.OpenModal({
			Name = "ZaynV100_PromptDialog",
			Title = title or "Enter Details",
			Width = 320,
		})
		if not modal then return end

		local _, box = C.TextInput(modal.Body, {
			Placeholder = placeholder or "Type here...",
			LayoutOrder = 1,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local row = Instance.new("Frame", modal.Body)
		row.Size = UDim2.new(1, 0, 0, 30)
		row.BackgroundTransparency = 1
		row.LayoutOrder = 2
		row.ZIndex = modal.Body.ZIndex + 1

		C.Button(row, {
			Size = UDim2.new(0.48, 0, 1, 0),
			Variant = "secondary",
			Text = "Cancel",
			TextSize = 10,
			ZIndex = row.ZIndex + 1,
			OnClick = modal.Close,
		})
		C.Button(row, {
			Size = UDim2.new(0.48, 0, 1, 0),
			Position = UDim2.new(0.52, 0, 0, 0),
			Variant = "primary",
			Text = confirmLabel or "Submit",
			TextSize = 10,
			ZIndex = row.ZIndex + 1,
			OnClick = function()
				local val = box.Text:match("^%s*(.-)%s*$") or ""
				if val ~= "" then
					modal.Close()
					if type(onConfirm) == "function" then
						task.spawn(onConfirm, val)
					end
				end
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION E : SAFE-RICHTEXT TOAST & GLOBAL BANNER SYSTEM]
	-- ===================================================================== --
	function Z100.UI.ShowToast(titleText, bodyText, accentColor, avatarUidOrName, onClickFn)
		local container = Z100.UI.ToastContainer
		if not container then return end
		local p = Z100.Theme.Get()

		local toast = Instance.new("Frame")
		toast.Name = "V100Toast"
		toast.Size = UDim2.new(1, 0, 0, 50)
		toast.BackgroundColor3 = p.SurfaceElev
		toast.BackgroundTransparency = 0.05
		toast.BorderSizePixel = 0
		toast.ClipsDescendants = true
		toast.ZIndex = 2001
		C.Corner(toast, Z100.Theme.Tokens.Radius.SM)
		C.Stroke(toast, accentColor or p.Accent, 1.3, 0.15)

		local accentBar = Instance.new("Frame", toast)
		accentBar.Size = UDim2.new(0, 3, 1, -12)
		accentBar.Position = UDim2.new(0, 5, 0, 6)
		accentBar.BackgroundColor3 = accentColor or p.Accent
		accentBar.BorderSizePixel = 0
		accentBar.ZIndex = 2002
		C.Corner(accentBar, Z100.Theme.Tokens.Radius.Pill)

		local txt = Instance.new("TextLabel", toast)
		txt.Size = UDim2.new(1, -20, 1, -6)
		txt.Position = UDim2.new(0, 14, 0, 3)
		txt.BackgroundTransparency = 1
		txt.Font = Z100.Theme.Tokens.Fonts.Body
		txt.TextSize = 10
		txt.TextColor3 = p.TextPrimary
		txt.TextXAlignment = Enum.TextXAlignment.Left
		txt.TextWrapped = true
		txt.ClipsDescendants = true
		txt.RichText = true
		txt.ZIndex = 2002
		txt.Text = "<b>" .. Util.EscapeRichText(tostring(titleText or "ZAYN V100")) .. "</b>\n"
			.. Util.RichFont(Util.SanitizePreviewText(tostring(bodyText or "")):sub(1, 70), p.TextSecondary, 10)

		if avatarUidOrName then
			txt.Size = UDim2.new(1, -56, 1, -6)
			txt.Position = UDim2.new(0, 48, 0, 3)
			local av = Instance.new("ImageLabel", toast)
			av.Size = UDim2.new(0, 30, 0, 30)
			av.Position = UDim2.new(0, 12, 0.5, -15)
			av.BackgroundColor3 = p.Card
			av.ScaleType = Enum.ScaleType.Crop
			av.ZIndex = 2002
			C.Corner(av, Z100.Theme.Tokens.Radius.Pill)

			local uidNum = tonumber(avatarUidOrName)
			if uidNum and uidNum > 0 then
				Util.LoadAvatarHeadshot(av, uidNum)
			else
				local acc = Util.GetAccount(tostring(avatarUidOrName))
				Util.LoadAvatarHeadshot(av, acc.UserId)
			end
		end

		toast.Parent = container

		if type(onClickFn) == "function" then
			local hit = Instance.new("TextButton", toast)
			hit.Size = UDim2.new(1, 0, 1, 0)
			hit.BackgroundTransparency = 1
			hit.Text = ""
			hit.ZIndex = 2004
			hit.MouseButton1Click:Connect(function()
				if Z100.UI.MainFrame and not Z100.UI.MainFrame.Visible then
					Z100.UI.MainFrame.Visible = true
				end
				pcall(onClickFn)
				if toast and toast.Parent then toast:Destroy() end
			end)
		end

		task.delay(3.8, function()
			if toast and toast.Parent then
				toast:Destroy()
			end
		end)
	end

	function Z100.UI.ShowGlobalBanner(msg)
		local root = Z100.UI.ScreenGui
		if not root then return end
		local p = Z100.Theme.Get()

		local old = root:FindFirstChild("ZaynV100_GlobalBanner")
		if old then old:Destroy() end

		local banner = Instance.new("Frame", root)
		banner.Name = "ZaynV100_GlobalBanner"
		banner.Size = UDim2.new(0, 360, 0, 38)
		banner.AnchorPoint = Vector2.new(0.5, 0)
		banner.Position = UDim2.new(0.5, 0, 0, 14)
		banner.BackgroundColor3 = p.SurfaceElev
		banner.ClipsDescendants = true
		banner.ZIndex = 3000
		C.Corner(banner, Z100.Theme.Tokens.Radius.SM)
		C.Stroke(banner, p.Gold, 1.5, 0)

		local lbl = Instance.new("TextLabel", banner)
		lbl.Size = UDim2.new(1, -20, 1, 0)
		lbl.Position = UDim2.new(0, 10, 0, 0)
		lbl.BackgroundTransparency = 1
		lbl.Font = Z100.Theme.Tokens.Fonts.Heading
		lbl.TextSize = 11
		lbl.TextColor3 = p.Gold
		lbl.TextWrapped = true
		lbl.Text = "[BROADCAST] " .. tostring(msg)
		lbl.ZIndex = 3001

		task.delay(6.5, function()
			if banner and banner.Parent then
				banner:Destroy()
			end
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 4 / 15 : LUXURY VIP DECORATIONS, 15 THEMES, 200+ STICKERS & FX ENGINE
-- ========================================================================= --

do
	-- ===================================================================== --
	-- [SECTION A : BASE STANDARD PROFILE APPEARANCE (NON-STORE DEFAULT)]
	-- ===================================================================== --
	Z100.Catalog.BaseProfileTheme = {
		id = "default_base",
		name = "Standard Obsidian",
		isBase = true,
		priceINR = 0,
		tag = "STANDARD",
		bg1 = Color3.fromRGB(9, 9, 15),
		bg2 = Color3.fromRGB(20, 13, 34),
		cardBg = Color3.fromRGB(16, 15, 26),
		border1 = Color3.fromRGB(157, 78, 255),
		border2 = Color3.fromRGB(108, 62, 235),
		accent = Color3.fromRGB(168, 88, 255),
		accent2 = Color3.fromRGB(118, 95, 255),
		buttonBg = Color3.fromRGB(142, 62, 245),
		buttonText = Color3.fromRGB(255, 255, 255),
		textColor = Color3.fromRGB(246, 247, 253),
		subText = Color3.fromRGB(160, 162, 192),
		particleColor = Color3.fromRGB(168, 88, 255),
		sparkleColor = Color3.fromRGB(218, 185, 255),
		animStyle = "standard_subtle",
		description = "Default V100 dark obsidian profile with smooth violet accent border.",
	}

	-- ===================================================================== --
	-- [SECTION B : 16 LUXURY VIP AVATAR DECORATIONS (Rs.300 EACH / Rs.799 BUNDLE)]
	-- ===================================================================== --
	Z100.Catalog.Decorations = {
		{
			id = "royal_gold_ring",
			name = "24K Sovereign Crown",
			priceINR = 300,
			tag = "VIP ROYAL",
			fxType = "vip_sovereign",
			accent = Color3.fromRGB(255, 218, 72),
			secondary = Color3.fromRGB(255, 148, 20),
			highlight = Color3.fromRGB(255, 250, 215),
			description = "Triple-bevel 24K molten gold halo with counter-rotating diamond crests.",
		},
		{
			id = "purple_neon_ring",
			name = "Obsidian Amethyst VIP",
			priceINR = 300,
			tag = "VIP NEON",
			fxType = "vip_dual_pulse",
			accent = Color3.fromRGB(185, 62, 255),
			secondary = Color3.fromRGB(255, 42, 198),
			highlight = Color3.fromRGB(245, 210, 255),
			description = "High-voltage amethyst-magenta dual-ring with breathing neon aura.",
		},
		{
			id = "diamond_frame",
			name = "Platinum Diamond Cut",
			priceINR = 300,
			tag = "LUXURY",
			fxType = "vip_diamond_cut",
			accent = Color3.fromRGB(235, 250, 255),
			secondary = Color3.fromRGB(132, 204, 255),
			highlight = Color3.fromRGB(255, 255, 255),
			description = "Precision platinum-diamond bezel with 4-point luxury specular glints.",
		},
		{
			id = "fire_aura",
			name = "Solar Inferno Aura",
			priceINR = 300,
			tag = "MYTHIC",
			fxType = "vip_solar_flare",
			accent = Color3.fromRGB(255, 86, 18),
			secondary = Color3.fromRGB(255, 218, 52),
			highlight = Color3.fromRGB(255, 245, 190),
			description = "Superheated solar corona ring with shimmering plasma flares.",
		},
		{
			id = "electric_aura",
			name = "Hyperion Plasma Arc",
			priceINR = 300,
			tag = "CYBER VIP",
			fxType = "vip_plasma_arc",
			accent = Color3.fromRGB(48, 224, 255),
			secondary = Color3.fromRGB(110, 118, 255),
			highlight = Color3.fromRGB(240, 252, 255),
			description = "High-frequency cyan plasma ring with synchronized voltage surges.",
		},
		{
			id = "galaxy_aura",
			name = "Astral Nebula Vortex",
			priceINR = 300,
			tag = "COSMIC",
			fxType = "vip_astral_vortex",
			accent = Color3.fromRGB(168, 68, 255),
			secondary = Color3.fromRGB(0, 226, 255),
			highlight = Color3.fromRGB(220, 245, 255),
			description = "Counter-orbiting deep nebula rings with binary stardust satellites.",
		},
		{
			id = "shadow_aura",
			name = "Crimson Eclipse Void",
			priceINR = 300,
			tag = "EMPEROR",
			fxType = "vip_eclipse_void",
			accent = Color3.fromRGB(255, 28, 76),
			secondary = Color3.fromRGB(122, 20, 218),
			highlight = Color3.fromRGB(255, 185, 200),
			description = "Dark obsidian eclipse ring pulsing with imperial crimson-violet light.",
		},
		{
			id = "angel_halo",
			name = "Celestial Seraph Ring",
			priceINR = 300,
			tag = "DIVINE",
			fxType = "vip_celestial",
			accent = Color3.fromRGB(255, 244, 178),
			secondary = Color3.fromRGB(190, 238, 255),
			highlight = Color3.fromRGB(255, 255, 255),
			description = "Radiant pearl-gold celestial halo with twin levitating light arcs.",
		},
		{
			id = "demon_horns",
			name = "Imperial Ruby Crest",
			priceINR = 300,
			tag = "EMPEROR",
			fxType = "vip_ruby_crest",
			accent = Color3.fromRGB(255, 34, 68),
			secondary = Color3.fromRGB(255, 148, 38),
			highlight = Color3.fromRGB(255, 220, 180),
			description = "Razor-sharp crimson-gold royal crest ring with rhythmic heartbeat glow.",
		},
		{
			id = "floating_diamonds",
			name = "Starlight Prism Gems",
			priceINR = 300,
			tag = "LUXURY",
			fxType = "vip_diamond_cut",
			accent = Color3.fromRGB(142, 242, 255),
			secondary = Color3.fromRGB(205, 152, 255),
			highlight = Color3.fromRGB(255, 255, 255),
			description = "Four faceted crystal diamonds gliding in smooth orbital precision.",
		},
		{
			id = "neon_particles",
			name = "Cyberpunk Photon Ring",
			priceINR = 300,
			tag = "CYBER VIP",
			fxType = "vip_astral_vortex",
			accent = Color3.fromRGB(0, 255, 215),
			secondary = Color3.fromRGB(255, 0, 178),
			highlight = Color3.fromRGB(255, 255, 255),
			description = "Dual-spectrum cyberpunk photon ring with high-velocity light nodes.",
		},
		{
			id = "animated_wings",
			name = "Aurelia Light Crest",
			priceINR = 300,
			tag = "LEGENDARY",
			fxType = "vip_sovereign",
			accent = Color3.fromRGB(255, 224, 118),
			secondary = Color3.fromRGB(186, 112, 255),
			highlight = Color3.fromRGB(255, 250, 230),
			description = "Sleek gilded-violet luxury halo with expanding shockwave aura.",
		},
		{
			id = "crystal_frame",
			name = "Glacial Quartz Bezel",
			priceINR = 300,
			tag = "ELEMENTAL",
			fxType = "vip_celestial",
			accent = Color3.fromRGB(132, 238, 255),
			secondary = Color3.fromRGB(92, 168, 255),
			highlight = Color3.fromRGB(245, 252, 255),
			description = "Frosted sapphire-quartz luxury bezel with crisp ice-blue shimmer.",
		},
		{
			id = "holographic_frame",
			name = "Liquid Chroma Prism",
			priceINR = 300,
			tag = "PRISM VIP",
			fxType = "vip_chroma_prism",
			accent = Color3.fromRGB(0, 245, 255),
			secondary = Color3.fromRGB(255, 62, 198),
			highlight = Color3.fromRGB(255, 255, 255),
			description = "Full-spectrum liquid holographic ring with expanding rainbow ripple.",
		},
		{
			id = "premium_badges_frame",
			name = "Grandmaster VIP Seal",
			priceINR = 300,
			tag = "ELITE VIP",
			fxType = "vip_sovereign",
			accent = Color3.fromRGB(255, 198, 48),
			secondary = Color3.fromRGB(168, 62, 255),
			highlight = Color3.fromRGB(255, 248, 200),
			description = "Prestige VIP royal seal combining 24K gold and deep royal violet.",
		},
		{
			id = "animated_avatar_fx",
			name = "Titanguard Apex Halo",
			priceINR = 300,
			tag = "ULTIMATE",
			fxType = "vip_apex_halo",
			accent = Color3.fromRGB(255, 205, 60),
			secondary = Color3.fromRGB(0, 235, 255),
			highlight = Color3.fromRGB(255, 255, 255),
			description = "Flagship triple-layer orbital spotlight with gold-cyan apex shimmer.",
		},
	}

	Z100.Catalog.DecorationMap = {}
	for _, dItem in ipairs(Z100.Catalog.Decorations) do
		Z100.Catalog.DecorationMap[dItem.id] = dItem
	end

	-- ===================================================================== --
	-- [SECTION C : 15 FULL PROFILE THEME PACKS (Rs.300 EACH / Rs.799 BUNDLE)]
	-- ===================================================================== --
	Z100.Catalog.ProfileThemes = {
		{
			id = "royal_gold",
			name = "Royal Gold",
			priceINR = 300,
			tag = "FLAGSHIP",
			bg1 = Color3.fromRGB(12, 10, 7),
			bg2 = Color3.fromRGB(52, 36, 10),
			cardBg = Color3.fromRGB(20, 17, 12),
			border1 = Color3.fromRGB(255, 224, 88),
			border2 = Color3.fromRGB(198, 134, 18),
			accent = Color3.fromRGB(255, 212, 65),
			accent2 = Color3.fromRGB(255, 154, 28),
			buttonBg = Color3.fromRGB(240, 182, 32),
			buttonText = Color3.fromRGB(16, 12, 6),
			textColor = Color3.fromRGB(255, 250, 238),
			subText = Color3.fromRGB(206, 184, 134),
			particleColor = Color3.fromRGB(255, 218, 78),
			sparkleColor = Color3.fromRGB(255, 246, 188),
			animStyle = "royal_shimmer",
			description = "24K obsidian-gold luxury theme with golden shimmer sweeps & particles.",
		},
		{
			id = "dark_emperor",
			name = "Dark Emperor",
			priceINR = 300,
			tag = "IMPERIAL",
			bg1 = Color3.fromRGB(6, 6, 9),
			bg2 = Color3.fromRGB(38, 12, 24),
			cardBg = Color3.fromRGB(14, 11, 18),
			border1 = Color3.fromRGB(224, 38, 78),
			border2 = Color3.fromRGB(255, 186, 56),
			accent = Color3.fromRGB(242, 52, 92),
			accent2 = Color3.fromRGB(255, 194, 68),
			buttonBg = Color3.fromRGB(192, 28, 64),
			buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(248, 242, 246),
			subText = Color3.fromRGB(180, 146, 160),
			particleColor = Color3.fromRGB(246, 56, 96),
			sparkleColor = Color3.fromRGB(255, 206, 96),
			animStyle = "imperial_pulse",
			description = "Matte obsidian imperial canvas lined with crimson-gold energy streaks.",
		},
		{
			id = "purple_galaxy",
			name = "Purple Galaxy",
			priceINR = 300,
			tag = "COSMIC",
			bg1 = Color3.fromRGB(10, 6, 26),
			bg2 = Color3.fromRGB(50, 16, 90),
			cardBg = Color3.fromRGB(19, 12, 42),
			border1 = Color3.fromRGB(188, 76, 255),
			border2 = Color3.fromRGB(70, 188, 255),
			accent = Color3.fromRGB(198, 90, 255),
			accent2 = Color3.fromRGB(85, 208, 255),
			buttonBg = Color3.fromRGB(148, 54, 240),
			buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(248, 244, 255),
			subText = Color3.fromRGB(178, 164, 220),
			particleColor = Color3.fromRGB(208, 132, 255),
			sparkleColor = Color3.fromRGB(178, 236, 255),
			animStyle = "nebula_drift",
			description = "Swirling amethyst galaxy backdrop with drifting astral stardust.",
		},
		{
			id = "cyber_neon",
			name = "Cyber Neon",
			priceINR = 300,
			tag = "CYBER",
			bg1 = Color3.fromRGB(10, 6, 22),
			bg2 = Color3.fromRGB(48, 8, 52),
			cardBg = Color3.fromRGB(18, 11, 34),
			border1 = Color3.fromRGB(0, 248, 255),
			border2 = Color3.fromRGB(255, 26, 162),
			accent = Color3.fromRGB(0, 248, 255),
			accent2 = Color3.fromRGB(255, 36, 168),
			buttonBg = Color3.fromRGB(224, 26, 142),
			buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(242, 252, 255),
			subText = Color3.fromRGB(172, 158, 210),
			particleColor = Color3.fromRGB(0, 248, 255),
			sparkleColor = Color3.fromRGB(255, 72, 198),
			animStyle = "cyber_scan",
			description = "High-contrast neon pink & cyan cyberpunk showcase with scanner sheen.",
		},
		{
			id = "diamond_luxury",
			name = "Diamond Luxury",
			priceINR = 300,
			tag = "LUXURY",
			bg1 = Color3.fromRGB(13, 16, 24),
			bg2 = Color3.fromRGB(40, 50, 74),
			cardBg = Color3.fromRGB(21, 26, 40),
			border1 = Color3.fromRGB(238, 250, 255),
			border2 = Color3.fromRGB(136, 196, 255),
			accent = Color3.fromRGB(234, 248, 255),
			accent2 = Color3.fromRGB(146, 206, 255),
			buttonBg = Color3.fromRGB(198, 234, 255),
			buttonText = Color3.fromRGB(12, 16, 28),
			textColor = Color3.fromRGB(255, 255, 255),
			subText = Color3.fromRGB(180, 198, 224),
			particleColor = Color3.fromRGB(236, 248, 255),
			sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "diamond_sparkle",
			description = "Brushed platinum & diamond-white luxury profile with bright glints.",
		},
		{
			id = "crimson_fire",
			name = "Crimson Fire",
			priceINR = 300,
			tag = "ELEMENTAL",
			bg1 = Color3.fromRGB(18, 5, 6),
			bg2 = Color3.fromRGB(68, 16, 10),
			cardBg = Color3.fromRGB(28, 10, 12),
			border1 = Color3.fromRGB(255, 86, 20),
			border2 = Color3.fromRGB(255, 216, 46),
			accent = Color3.fromRGB(255, 96, 28),
			accent2 = Color3.fromRGB(255, 216, 56),
			buttonBg = Color3.fromRGB(224, 52, 20),
			buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(255, 244, 238),
			subText = Color3.fromRGB(208, 152, 140),
			particleColor = Color3.fromRGB(255, 116, 30),
			sparkleColor = Color3.fromRGB(255, 226, 82),
			animStyle = "fire_rise",
			description = "Volcanic crimson inferno with rising glowing embers & lava borders.",
		},
		{
			id = "ice_crystal",
			name = "Ice Crystal",
			priceINR = 300,
			tag = "ELEMENTAL",
			bg1 = Color3.fromRGB(6, 15, 26),
			bg2 = Color3.fromRGB(16, 50, 80),
			cardBg = Color3.fromRGB(11, 26, 44),
			border1 = Color3.fromRGB(132, 240, 255),
			border2 = Color3.fromRGB(236, 252, 255),
			accent = Color3.fromRGB(136, 240, 255),
			accent2 = Color3.fromRGB(226, 250, 255),
			buttonBg = Color3.fromRGB(46, 186, 238),
			buttonText = Color3.fromRGB(8, 16, 26),
			textColor = Color3.fromRGB(242, 252, 255),
			subText = Color3.fromRGB(154, 206, 230),
			particleColor = Color3.fromRGB(186, 246, 255),
			sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "frost_drift",
			description = "Frosted arctic crystal glassmorphism with icy prismatic glimmers.",
		},
		{
			id = "shadow_lord",
			name = "Shadow Lord",
			priceINR = 300,
			tag = "MYTHIC",
			bg1 = Color3.fromRGB(5, 5, 8),
			bg2 = Color3.fromRGB(26, 9, 36),
			cardBg = Color3.fromRGB(11, 10, 18),
			border1 = Color3.fromRGB(148, 36, 238),
			border2 = Color3.fromRGB(238, 26, 76),
			accent = Color3.fromRGB(168, 56, 255),
			accent2 = Color3.fromRGB(246, 36, 86),
			buttonBg = Color3.fromRGB(118, 28, 198),
			buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(240, 236, 248),
			subText = Color3.fromRGB(146, 138, 172),
			particleColor = Color3.fromRGB(158, 46, 246),
			sparkleColor = Color3.fromRGB(255, 46, 96),
			animStyle = "shadow_pulse",
			description = "Pitch-black eclipse sanctuary pulsing with dark violet-crimson energy.",
		},
		{
			id = "angelic_heaven",
			name = "Angelic Heaven",
			priceINR = 300,
			tag = "DIVINE",
			bg1 = Color3.fromRGB(18, 20, 32),
			bg2 = Color3.fromRGB(56, 50, 68),
			cardBg = Color3.fromRGB(26, 27, 42),
			border1 = Color3.fromRGB(255, 244, 186),
			border2 = Color3.fromRGB(186, 236, 255),
			accent = Color3.fromRGB(255, 242, 176),
			accent2 = Color3.fromRGB(192, 238, 255),
			buttonBg = Color3.fromRGB(246, 224, 126),
			buttonText = Color3.fromRGB(20, 18, 26),
			textColor = Color3.fromRGB(255, 253, 246),
			subText = Color3.fromRGB(204, 206, 226),
			particleColor = Color3.fromRGB(255, 248, 206),
			sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "divine_glow",
			description = "Celestial pearl-gold sanctuary with floating ethereal light motes.",
		},
		{
			id = "toxic_green",
			name = "Toxic Green",
			priceINR = 300,
			tag = "CYBER",
			bg1 = Color3.fromRGB(5, 14, 9),
			bg2 = Color3.fromRGB(12, 50, 24),
			cardBg = Color3.fromRGB(10, 24, 16),
			border1 = Color3.fromRGB(46, 255, 112),
			border2 = Color3.fromRGB(186, 255, 42),
			accent = Color3.fromRGB(50, 255, 120),
			accent2 = Color3.fromRGB(192, 255, 56),
			buttonBg = Color3.fromRGB(22, 198, 90),
			buttonText = Color3.fromRGB(6, 16, 10),
			textColor = Color3.fromRGB(238, 255, 242),
			subText = Color3.fromRGB(144, 200, 160),
			particleColor = Color3.fromRGB(56, 255, 122),
			sparkleColor = Color3.fromRGB(216, 255, 102),
			animStyle = "toxic_surge",
			description = "Radioactive emerald-lime bio-glow with rising neon plasma motes.",
		},
		{
			id = "ocean_blue",
			name = "Ocean Blue",
			priceINR = 300,
			tag = "ELEMENTAL",
			bg1 = Color3.fromRGB(5, 12, 26),
			bg2 = Color3.fromRGB(10, 44, 86),
			cardBg = Color3.fromRGB(10, 22, 46),
			border1 = Color3.fromRGB(0, 198, 255),
			border2 = Color3.fromRGB(46, 112, 255),
			accent = Color3.fromRGB(26, 206, 255),
			accent2 = Color3.fromRGB(66, 132, 255),
			buttonBg = Color3.fromRGB(18, 138, 238),
			buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(240, 248, 255),
			subText = Color3.fromRGB(146, 190, 228),
			particleColor = Color3.fromRGB(66, 216, 255),
			sparkleColor = Color3.fromRGB(196, 242, 255),
			animStyle = "ocean_wave",
			description = "Deep abyssal sapphire waves with bioluminescent aqua shimmer.",
		},
		{
			id = "cosmic_universe",
			name = "Cosmic Universe",
			priceINR = 300,
			tag = "LEGENDARY",
			bg1 = Color3.fromRGB(8, 6, 20),
			bg2 = Color3.fromRGB(42, 14, 66),
			cardBg = Color3.fromRGB(16, 12, 34),
			border1 = Color3.fromRGB(255, 62, 196),
			border2 = Color3.fromRGB(0, 236, 255),
			accent = Color3.fromRGB(255, 76, 206),
			accent2 = Color3.fromRGB(0, 236, 255),
			buttonBg = Color3.fromRGB(182, 42, 228),
			buttonText = Color3.fromRGB(255, 255, 255),
			textColor = Color3.fromRGB(250, 246, 255),
			subText = Color3.fromRGB(180, 168, 214),
			particleColor = Color3.fromRGB(255, 116, 222),
			sparkleColor = Color3.fromRGB(112, 246, 255),
			animStyle = "cosmic_spin",
			description = "Multi-color supernova universe canvas with dual-tone starfield.",
		},
		{
			id = "holographic",
			name = "Holographic",
			priceINR = 300,
			tag = "PRISM",
			bg1 = Color3.fromRGB(12, 16, 28),
			bg2 = Color3.fromRGB(38, 24, 64),
			cardBg = Color3.fromRGB(18, 22, 40),
			border1 = Color3.fromRGB(112, 255, 236),
			border2 = Color3.fromRGB(236, 126, 255),
			accent = Color3.fromRGB(116, 255, 238),
			accent2 = Color3.fromRGB(236, 132, 255),
			buttonBg = Color3.fromRGB(96, 218, 218),
			buttonText = Color3.fromRGB(12, 16, 26),
			textColor = Color3.fromRGB(248, 252, 255),
			subText = Color3.fromRGB(176, 194, 224),
			particleColor = Color3.fromRGB(152, 250, 246),
			sparkleColor = Color3.fromRGB(246, 186, 255),
			animStyle = "holo_prism",
			description = "Iridescent liquid-prism glass with live shifting chroma borders.",
		},
		{
			id = "black_diamond",
			name = "Black Diamond",
			priceINR = 300,
			tag = "LUXURY",
			bg1 = Color3.fromRGB(4, 4, 6),
			bg2 = Color3.fromRGB(24, 26, 34),
			cardBg = Color3.fromRGB(11, 12, 16),
			border1 = Color3.fromRGB(246, 248, 255),
			border2 = Color3.fromRGB(96, 106, 128),
			accent = Color3.fromRGB(236, 240, 250),
			accent2 = Color3.fromRGB(146, 158, 184),
			buttonBg = Color3.fromRGB(234, 238, 246),
			buttonText = Color3.fromRGB(10, 10, 14),
			textColor = Color3.fromRGB(250, 250, 255),
			subText = Color3.fromRGB(154, 160, 178),
			particleColor = Color3.fromRGB(222, 230, 244),
			sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "stealth_sheen",
			description = "Ultra-minimalist jet-black carbon diamond finish with silver glints.",
		},
		{
			id = "electric_storm",
			name = "Electric Storm",
			priceINR = 300,
			tag = "ELEMENTAL",
			bg1 = Color3.fromRGB(6, 10, 24),
			bg2 = Color3.fromRGB(18, 30, 76),
			cardBg = Color3.fromRGB(12, 18, 40),
			border1 = Color3.fromRGB(72, 218, 255),
			border2 = Color3.fromRGB(148, 86, 255),
			accent = Color3.fromRGB(86, 226, 255),
			accent2 = Color3.fromRGB(168, 106, 255),
			buttonBg = Color3.fromRGB(46, 168, 255),
			buttonText = Color3.fromRGB(8, 12, 24),
			textColor = Color3.fromRGB(242, 250, 255),
			subText = Color3.fromRGB(156, 188, 230),
			particleColor = Color3.fromRGB(112, 232, 255),
			sparkleColor = Color3.fromRGB(255, 255, 255),
			animStyle = "storm_flash",
			description = "High-voltage thundercloud atmosphere with crackling plasma flashes.",
		},
	}

	Z100.Catalog.ProfileThemeMap = {}
	for _, tItem in ipairs(Z100.Catalog.ProfileThemes) do
		Z100.Catalog.ProfileThemeMap[tItem.id] = tItem
	end

	function Z100.Catalog.ResolveProfileTheme(themeId)
		if themeId and Z100.Catalog.ProfileThemeMap[themeId] then
			return Z100.Catalog.ProfileThemeMap[themeId]
		end
		return Z100.Catalog.BaseProfileTheme
	end

	-- ===================================================================== --
	-- [SECTION D : ANIMATED BADGES & 200+ CUSTOM STICKERS PACK]
	-- ===================================================================== --
	Z100.Catalog.Badges = {
		CREATOR = { label = "OWNER",  c1 = Color3.fromRGB(0, 235, 255),   c2 = Color3.fromRGB(255, 52, 192),  bg = Color3.fromRGB(26, 12, 44) },
		VIP     = { label = "VIP",    c1 = Color3.fromRGB(255, 216, 66),  c2 = Color3.fromRGB(255, 142, 22),  bg = Color3.fromRGB(40, 26, 10) },
		RADIO   = { label = "RADIO",  c1 = Color3.fromRGB(0, 245, 185),   c2 = Color3.fromRGB(0, 168, 255),   bg = Color3.fromRGB(10, 32, 38) },
		MUSIC   = { label = "STUDIO", c1 = Color3.fromRGB(0, 245, 185),   c2 = Color3.fromRGB(0, 168, 255),   bg = Color3.fromRGB(10, 32, 38) },
		LEGEND  = { label = "LEGEND", c1 = Color3.fromRGB(188, 72, 255),  c2 = Color3.fromRGB(255, 62, 178),  bg = Color3.fromRGB(30, 12, 46) },
		ELITE   = { label = "ELITE",  c1 = Color3.fromRGB(0, 222, 255),   c2 = Color3.fromRGB(58, 118, 255),  bg = Color3.fromRGB(10, 26, 48) },
		OG      = { label = "OG",     c1 = Color3.fromRGB(255, 106, 42),  c2 = Color3.fromRGB(255, 46, 96),   bg = Color3.fromRGB(42, 14, 18) },
	}

	local rawStickers = {
		"81131373496932", "87270658272764", "88879794421294", "76603582829185",
		"12323660650", "12623721060", "11419713314", "11419709766",
		"11419703493", "11419707443", "11419719540", "11419717830",
		"77649364", "4575171289", "2939688117", "377662481", "8602843662",
		"84406977929953", "99638752080138", "11648237431", "5883531940",
		"9597834616", "12573542769", "13297237968", "135055229700449",
		"14164452624", "118477781128724", "83990024276263", "15404150022",
		"168290988", "15149485377", "14742201370", "13329191544", "12753246648",
		"15314865297", "13276722238", "13249175283", "7037371946", "13967189767",
		"443560505", "13116796587", "14493140295", "2888515085", "13231918877",
		"9086717675", "14833591986", "16360873499", "6818722708", "11623459250",
		"12623079321", "12053823662", "12166869426", "8182380790", "11345695781",
		"8456743354", "1256360176", "8768749220", "5292514021", "999768230",
		"5407493180", "7733028325", "125989715201434", "10647500234", "716863728",
		"6782774868", "6994151853", "1300344098", "9165727833", "6330794400",
		"7556499349", "2526156072", "1453449619", "562995176", "12469870064",
		"598216372", "8698296249", "5903467384", "10908290816", "7841526286",
		"593859098", "7115067559", "11720860736", "117835306190098", "6045731887",
		"9948638664", "7552400717", "347860305", "6555037286", "9385438651",
		"2583962647", "164257379", "10135822340", "10958368441", "7377232515",
		"10979508572", "5808569143", "108448993475959", "5690340480", "5207537160",
		"8564974306", "83677040163363", "72687512455219", "128965568153551",
		"87410449404372", "76757365751988", "97531898393056", "87239554144904",
		"72793460663497", "108283809544243", "71992024065641", "16022747924",
		"138721634729987", "90357041968118", "136413255954959", "100722574482118",
		"70439907124750", "95112780943766", "112758420253845", "130819442854007",
		"87693756574279", "105612301516352", "124268818508779", "86402817297314",
		"15725480856", "11257388490", "16116414577", "128857855373749",
		"11920416812", "13948817339", "16007326492", "107949395268622",
		"77449075537615", "91965007204396", "108550928457595", "135700976643537",
		"71442089462191", "124047412639555", "90286953844894", "83671542566237",
		"96930545429149", "74143981281416", "75030286063678", "81437059666138",
		"129040222524985", "85407192167743", "98946997706325", "100287950037286",
		"80072297841157", "96077354717088", "96161460480890", "138169899581401",
		"106236025715477", "116799405", "102243712812624", "95770046851932",
		"124145396344946", "86278563388796", "113540856419753", "115062400395026",
		"107679067587993", "106503865025496", "111616336841381", "134676873059671",
		"108796531608917", "107991336904158", "102923210652647", "127600871692693",
		"116671713835756", "91554946838716", "129299999390074", "112947637609310",
		"9535816766", "113433225859507", "129716842531162", "120533300214549",
		"121648840999566", "18260819726", "16199278981", "17597703320",
		"13166065031", "120578004452417", "12729122625", "9897741285",
		"130121292590990", "14036814111", "128535076379472", "12410868506",
		"88936593668553", "100088928101922", "16450680734", "12028496352",
		"12028382065", "18974318836", "86247165299072", "16172341273",
		"81322691393605", "14107602842", "124905421403275", "104386409157529",
		"96811408303163", "94625331166483", "92064377599037", "103845863474380",
		"90727287236387", "7530801913", "14412069881", "88780855152800",
		"139094555259200", "17894229494", "96463708021010", "17883713384",
		"18355912002", "10180536602", "11818627075", "9142678957", "2245118763",
		"2094272667", "2790989672", "3072000000", "11648246819", "10149736922",
		"1049903144", "5663084305", "14790980059", "10982686736", "6754961478",
		"6892957751", "14334644220", "7118722842",
	}

	Z100.Catalog.Stickers = {}
	do
		local seenStk = {}
		for _, id in ipairs(rawStickers) do
			if not seenStk[id] then
				seenStk[id] = true
				table.insert(Z100.Catalog.Stickers, id)
			end
		end
	end

	-- ===================================================================== --
	-- [SECTION E : LUXURY VIP AVATAR DECORATION ENGINE (ZERO CARTOON SHAPES)]
	-- ===================================================================== --
	function Z100.Anim.PlaySequentialEntrance(rootCard)
		if Z100.State.Prefs.AntiLagMode or Z100.State.Prefs.ReduceMotion then
			return
		end
		if not rootCard or not rootCard.Parent then return end
		local sc = rootCard:FindFirstChild("V100EntranceScale") or Instance.new("UIScale", rootCard)
		sc.Name = "V100EntranceScale"
		sc.Scale = 0.96
		Z100.Theme.Tween(sc, Z100.Theme.Tokens.Timing.Pop, { Scale = 1.0 })
	end

	function Z100.Anim.ClearAvatarDecoration(container)
		if not container then return end
		local oldId = container:GetAttribute("V100DecorAnimId")
		if oldId then
			Z100.Anim.Unregister(oldId)
			container:SetAttribute("V100DecorAnimId", nil)
		end
		local oldFx = container:FindFirstChild("V100AvatarDecorFX")
		if oldFx then oldFx:Destroy() end
	end

	function Z100.Anim.ApplyAvatarDecoration(container, decorId, compactMode)
		if not container or not container:IsA("GuiObject") then return end
		Z100.Anim.ClearAvatarDecoration(container)

		if not decorId or decorId == "" or decorId == "none" then return end
		local decor = Z100.Catalog.DecorationMap[decorId]
		if not decor then return end

		local isCompact = compactMode == true
		local baseZ = (container.ZIndex or 10) + 2
		local hiCol = decor.highlight or Color3.fromRGB(255, 255, 255)

		local fxRoot = Instance.new("Frame")
		fxRoot.Name = "V100AvatarDecorFX"
		fxRoot.Size = UDim2.new(1, 0, 1, 0)
		fxRoot.Position = UDim2.new(0.5, 0, 0.5, 0)
		fxRoot.AnchorPoint = Vector2.new(0.5, 0.5)
		fxRoot.BackgroundTransparency = 1
		fxRoot.ZIndex = baseZ
		fxRoot.Parent = container

		-- Layer 1: Inner Razor Metallic Bevel Ring
		local innerRing = Instance.new("Frame", fxRoot)
		innerRing.Size = UDim2.new(1, isCompact and 2 or 3, 1, isCompact and 2 or 3)
		innerRing.Position = UDim2.new(0.5, 0, 0.5, 0)
		innerRing.AnchorPoint = Vector2.new(0.5, 0.5)
		innerRing.BackgroundTransparency = 1
		innerRing.ZIndex = baseZ + 2
		Instance.new("UICorner", innerRing).CornerRadius = UDim.new(1, 0)

		local innerStroke = Instance.new("UIStroke", innerRing)
		innerStroke.Thickness = isCompact and 1.2 or 1.6
		innerStroke.Color = Color3.fromRGB(255, 255, 255)
		innerStroke.Transparency = 0.1
		local innerGrad = Instance.new("UIGradient", innerStroke)
		innerGrad.Color = ColorSequence.new({
			ColorSequenceKeypoint.new(0.0, hiCol),
			ColorSequenceKeypoint.new(0.25, decor.accent),
			ColorSequenceKeypoint.new(0.5, decor.secondary),
			ColorSequenceKeypoint.new(0.75, decor.accent),
			ColorSequenceKeypoint.new(1.0, hiCol),
		})

		-- Layer 2: Primary High-Gloss Luxury Ring
		local mainRing = Instance.new("Frame", fxRoot)
		mainRing.Size = UDim2.new(1, isCompact and 5 or 8, 1, isCompact and 5 or 8)
		mainRing.Position = UDim2.new(0.5, 0, 0.5, 0)
		mainRing.AnchorPoint = Vector2.new(0.5, 0.5)
		mainRing.BackgroundTransparency = 1
		mainRing.ZIndex = baseZ + 1
		Instance.new("UICorner", mainRing).CornerRadius = UDim.new(1, 0)

		local mainStroke = Instance.new("UIStroke", mainRing)
		mainStroke.Thickness = isCompact and 1.8 or 2.6
		mainStroke.Color = Color3.fromRGB(255, 255, 255)
		local mainGrad = Instance.new("UIGradient", mainStroke)
		mainGrad.Color = ColorSequence.new({
			ColorSequenceKeypoint.new(0.0, decor.accent),
			ColorSequenceKeypoint.new(0.35, hiCol),
			ColorSequenceKeypoint.new(0.65, decor.secondary),
			ColorSequenceKeypoint.new(1.0, decor.accent),
		})

		-- Layer 3: Outer Soft Ambient VIP Halo
		local haloRing = Instance.new("Frame", fxRoot)
		haloRing.Size = UDim2.new(1, isCompact and 9 or 14, 1, isCompact and 9 or 14)
		haloRing.Position = UDim2.new(0.5, 0, 0.5, 0)
		haloRing.AnchorPoint = Vector2.new(0.5, 0.5)
		haloRing.BackgroundTransparency = 1
		haloRing.ZIndex = baseZ
		Instance.new("UICorner", haloRing).CornerRadius = UDim.new(1, 0)

		local haloStroke = Instance.new("UIStroke", haloRing)
		haloStroke.Thickness = isCompact and 1.0 or 1.8
		haloStroke.Color = decor.accent
		haloStroke.Transparency = 0.45
		local haloGrad = Instance.new("UIGradient", haloStroke)
		haloGrad.Color = ColorSequence.new(decor.accent, decor.secondary)

		-- Precision Faceted Jewel Nodes
		local function createJewelNodes(count, sizePx, c1, c2)
			if isCompact then return {} end
			local nodes = {}
			for i = 1, count do
				local j = Instance.new("Frame", fxRoot)
				j.Size = UDim2.new(0, sizePx, 0, sizePx)
				j.AnchorPoint = Vector2.new(0.5, 0.5)
				j.BackgroundColor3 = (i % 2 == 0) and c2 or c1
				j.BorderSizePixel = 0
				j.Rotation = 45
				j.ZIndex = baseZ + 4
				Instance.new("UICorner", j).CornerRadius = UDim.new(0, 1)

				local jStroke = Instance.new("UIStroke", j)
				jStroke.Thickness = 0.8
				jStroke.Color = hiCol
				jStroke.Transparency = 0.25

				table.insert(nodes, {
					obj = j,
					phase = (i - 1) * (math.pi * 2 / count),
					idx = i,
				})
			end
			return nodes
		end

		local fx = decor.fxType
		local animId = nil

		if fx == "vip_sovereign" then
			local jewels = createJewelNodes(4, 5, decor.accent, hiCol)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 115) % 360
				mainGrad.Rotation = (-now * 85) % 360
				haloGrad.Rotation = (now * 60) % 360
				local pulse = (math.sin(now * 2.8) + 1) * 0.5
				haloStroke.Transparency = 0.28 + pulse * 0.34
				for _, j in ipairs(jewels) do
					local a = now * 1.15 + j.phase
					j.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.56, 0, 0.5 + math.sin(a) * 0.56, 0)
					j.obj.BackgroundTransparency = 0.08 + math.abs(math.sin(now * 3.0 + j.phase)) * 0.45
				end
			end, false)

		elseif fx == "vip_diamond_cut" then
			local jewels = createJewelNodes(4, 5, hiCol, decor.secondary)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 140) % 360
				mainGrad.Rotation = (-now * 110) % 360
				local glint = math.abs(math.sin(now * 3.4))
				haloStroke.Transparency = 0.25 + (1 - glint) * 0.45
				for _, j in ipairs(jewels) do
					local a = now * 0.95 + j.phase
					j.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.57, 0, 0.5 + math.sin(a) * 0.57, 0)
					j.obj.Rotation = (now * 90 + j.idx * 45) % 360
				end
			end, false)

		elseif fx == "vip_chroma_prism" then
			animId = Z100.Anim.Register(fxRoot, function(now)
				local h1 = (now * 0.24) % 1
				local c1 = Color3.fromHSV(h1, 0.85, 1)
				local c2 = Color3.fromHSV((h1 + 0.33) % 1, 0.85, 1)
				local c3 = Color3.fromHSV((h1 + 0.66) % 1, 0.85, 1)
				mainGrad.Color = ColorSequence.new({
					ColorSequenceKeypoint.new(0, c1),
					ColorSequenceKeypoint.new(0.5, c2),
					ColorSequenceKeypoint.new(1, c3),
				})
				innerGrad.Color = ColorSequence.new(c2, c1)
				mainGrad.Rotation = (now * 130) % 360
				innerGrad.Rotation = (-now * 165) % 360
				local wave = (now * 0.9) % 1
				local pad = (isCompact and 5 or 8) + math.floor(wave * (isCompact and 6 or 12))
				haloRing.Size = UDim2.new(1, pad, 1, pad)
				haloStroke.Color = c1
				haloStroke.Transparency = 0.2 + wave * 0.8
			end, false)

		elseif fx == "vip_plasma_arc" or fx == "vip_solar_flare" then
			local sparks = createJewelNodes(3, 4, decor.accent, hiCol)
			animId = Z100.Anim.Register(fxRoot, function(now)
				mainGrad.Rotation = (now * 240) % 360
				innerGrad.Rotation = (-now * 190) % 360
				local surge = (math.sin(now * 9) + 1) * 0.5
				mainStroke.Thickness = (isCompact and 1.8 or 2.4) + surge * 0.9
				haloStroke.Transparency = 0.22 + (1 - surge) * 0.48
				for _, s in ipairs(sparks) do
					local a = now * 2.4 + s.phase
					s.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.56, 0, 0.5 + math.sin(a) * 0.56, 0)
					s.obj.BackgroundTransparency = surge > 0.45 and 0.05 or 0.55
				end
			end, false)

		elseif fx == "vip_apex_halo" then
			local jewels = createJewelNodes(4, 5, decor.accent, decor.secondary)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 160) % 360
				mainGrad.Rotation = (-now * 125) % 360
				haloGrad.Rotation = (now * 95) % 360
				local wave = (now * 0.75) % 1
				local pad = (isCompact and 6 or 9) + math.floor(wave * (isCompact and 5 or 11))
				haloRing.Size = UDim2.new(1, pad, 1, pad)
				haloStroke.Transparency = 0.22 + wave * 0.78
				for _, j in ipairs(jewels) do
					local dir = (j.idx % 2 == 0) and 1 or -1
					local a = now * (1.45 * dir) + j.phase
					j.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.57, 0, 0.5 + math.sin(a) * 0.57, 0)
				end
			end, false)

		else
			local nodes = createJewelNodes(3, 4, decor.accent, decor.secondary)
			animId = Z100.Anim.Register(fxRoot, function(now)
				innerGrad.Rotation = (now * 135) % 360
				mainGrad.Rotation = (-now * 105) % 360
				haloGrad.Rotation = (now * 75) % 360
				local breathe = (math.sin(now * 2.6) + 1) * 0.5
				haloStroke.Transparency = 0.25 + breathe * 0.38
				for _, n in ipairs(nodes) do
					local a = now * 1.35 + n.phase
					n.obj.Position = UDim2.new(0.5 + math.cos(a) * 0.56, 0, 0.5 + math.sin(a) * 0.56, 0)
					n.obj.BackgroundTransparency = 0.1 + breathe * 0.35
				end
			end, false)
		end

		if animId then
			container:SetAttribute("V100DecorAnimId", animId)
		end
	end

	-- Full Coordinated Profile Background, Border, Ambient Orbs, Particles, Sparkles & Light Sweep
	function Z100.Anim.ApplyFullProfileEffects(heroCard, bgGrad, themeObj, isPremiumVisual)
		if not heroCard or not themeObj then return end

		for _, oldName in ipairs({ "V100Particles", "V100Sparkles", "V100LightSweep", "V100GeoShapes" }) do
			local oldObj = heroCard:FindFirstChild(oldName)
			if oldObj then
				local aId = oldObj:GetAttribute("AnimId")
				if aId then Z100.Anim.Unregister(aId) end
				oldObj:Destroy()
			end
		end
		local oldBorderId = heroCard:GetAttribute("V100BorderAnimId")
		if oldBorderId then
			Z100.Anim.Unregister(oldBorderId)
			heroCard:SetAttribute("V100BorderAnimId", nil)
		end

		heroCard.BackgroundColor3 = themeObj.cardBg
		if bgGrad then
			bgGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2)
		end

		-- 1. Glowing Rotating Border + Subtle Shifting Background Gradient
		local stroke = heroCard:FindFirstChild("V100ProfileBorder") or Instance.new("UIStroke", heroCard)
		stroke.Name = "V100ProfileBorder"
		stroke.Thickness = isPremiumVisual and 2.0 or 1.4
		stroke.Color = Color3.fromRGB(255, 255, 255)
		stroke.Transparency = 0.08

		local sGrad = stroke:FindFirstChild("BorderGrad") or Instance.new("UIGradient", stroke)
		sGrad.Name = "BorderGrad"
		sGrad.Color = ColorSequence.new({
			ColorSequenceKeypoint.new(0.0, themeObj.border1),
			ColorSequenceKeypoint.new(0.5, themeObj.border2),
			ColorSequenceKeypoint.new(1.0, themeObj.border1),
		})

		local borderAnimId = Z100.Anim.Register(heroCard, function(now)
			if themeObj.animStyle == "holo_prism" then
				local h = (now * 0.22) % 1
				sGrad.Color = ColorSequence.new(Color3.fromHSV(h, 0.85, 1), Color3.fromHSV((h + 0.4) % 1, 0.85, 1))
			end
			sGrad.Rotation = (now * (isPremiumVisual and 95 or 45)) % 360
			if bgGrad and not Z100.State.Prefs.ReduceMotion then
				bgGrad.Rotation = 132 + math.sin(now * 0.7) * 28
			end
		end, false)
		heroCard:SetAttribute("V100BorderAnimId", borderAnimId)

		local prefs = Z100.State.Prefs
		if prefs.AntiLagMode or prefs.ReduceMotion or not prefs.ParticlesEnabled or prefs.AnimIntensity == "Low" then
			return
		end

		local baseZ = (heroCard.ZIndex or 24) + 1
		local densityMult = (prefs.AnimIntensity == "High") and 1.0 or 0.6

		-- 2. Subtle Animated Ambient Orbs
		local shapeLayer = Instance.new("Frame", heroCard)
		shapeLayer.Name = "V100GeoShapes"
		shapeLayer.Size = UDim2.new(1, 0, 1, 0)
		shapeLayer.BackgroundTransparency = 1
		shapeLayer.ClipsDescendants = true
		shapeLayer.ZIndex = baseZ

		local orbA = Instance.new("Frame", shapeLayer)
		orbA.Size = UDim2.new(0, 100, 0, 100)
		orbA.BackgroundColor3 = themeObj.accent
		orbA.BackgroundTransparency = 0.88
		orbA.BorderSizePixel = 0
		orbA.ZIndex = baseZ
		Instance.new("UICorner", orbA).CornerRadius = UDim.new(1, 0)

		local orbB = Instance.new("Frame", shapeLayer)
		orbB.Size = UDim2.new(0, 80, 0, 80)
		orbB.BackgroundColor3 = themeObj.accent2
		orbB.BackgroundTransparency = 0.89
		orbB.BorderSizePixel = 0
		orbB.ZIndex = baseZ
		Instance.new("UICorner", orbB).CornerRadius = UDim.new(1, 0)

		local shapeAnimId = Z100.Anim.Register(shapeLayer, function(now)
			orbA.Position = UDim2.new(0.05 + math.sin(now * 0.5) * 0.08, 0, -0.15 + math.cos(now * 0.4) * 0.1, 0)
			orbB.Position = UDim2.new(0.72 + math.cos(now * 0.45) * 0.08, 0, 0.52 + math.sin(now * 0.55) * 0.12, 0)
		end, true)
		shapeLayer:SetAttribute("AnimId", shapeAnimId)

		-- 3. Floating Particles Layer
		local pLayer = Instance.new("Frame", heroCard)
		pLayer.Name = "V100Particles"
		pLayer.Size = UDim2.new(1, 0, 1, 0)
		pLayer.BackgroundTransparency = 1
		pLayer.ClipsDescendants = true
		pLayer.ZIndex = baseZ + 1

		local pCount = math.max(5, math.floor((isPremiumVisual and 11 or 6) * densityMult))
		local dots = {}
		for idx = 1, pCount do
			local dot = Instance.new("Frame", pLayer)
			local sz = math.random(2, 4)
			dot.Size = UDim2.new(0, sz, 0, sz)
			dot.BackgroundColor3 = themeObj.particleColor
			dot.BorderSizePixel = 0
			dot.ZIndex = baseZ + 1
			Instance.new("UICorner", dot).CornerRadius = UDim.new(1, 0)
			table.insert(dots, {
				obj = dot,
				x = math.random(5, 95) / 100,
				spd = 0.08 + math.random(1, 9) / 85,
				off = math.random(0, 100) / 100,
				sway = math.random(2, 5) / 100,
			})
		end

		local pAnimId = Z100.Anim.Register(pLayer, function(now)
			for idx, pt in ipairs(dots) do
				local prog = (now * pt.spd + pt.off) % 1
				pt.obj.Position = UDim2.new(pt.x + math.sin(now * 1.7 + idx) * pt.sway, 0, 1.05 - prog * 1.15, 0)
				pt.obj.BackgroundTransparency = 1 - (math.sin(prog * math.pi) * 0.72)
			end
		end, true)
		pLayer:SetAttribute("AnimId", pAnimId)

		-- 4. Twinkling Diamond Sparkles Layer (Pure Frame shapes — ZERO boxes!)
		local spLayer = Instance.new("Frame", heroCard)
		spLayer.Name = "V100Sparkles"
		spLayer.Size = UDim2.new(1, 0, 1, 0)
		spLayer.BackgroundTransparency = 1
		spLayer.ClipsDescendants = true
		spLayer.ZIndex = baseZ + 2

		local spCount = math.max(3, math.floor((isPremiumVisual and 6 or 3) * densityMult))
		local sparkles = {}
		for idx = 1, spCount do
			local sp = Instance.new("Frame", spLayer)
			local sz = math.random(4, 6)
			sp.Size = UDim2.new(0, sz, 0, sz)
			sp.Position = UDim2.new(math.random(8, 92) / 100, 0, math.random(10, 88) / 100, 0)
			sp.BackgroundColor3 = themeObj.sparkleColor
			sp.BorderSizePixel = 0
			sp.Rotation = 45
			sp.ZIndex = baseZ + 2
			table.insert(sparkles, { obj = sp, phase = idx * 1.4, rate = 2.4 + (idx % 3) * 0.7 })
		end

		local spAnimId = Z100.Anim.Register(spLayer, function(now)
			for _, s in ipairs(sparkles) do
				local glow = (math.sin(now * s.rate + s.phase) + 1) * 0.5
				s.obj.BackgroundTransparency = 1 - (glow * 0.85)
				s.obj.Rotation = (now * 50 + s.phase * 20) % 360
			end
		end, true)
		spLayer:SetAttribute("AnimId", spAnimId)

		-- 5. Moving Light Streak Sweep (Premium Themes)
		if isPremiumVisual then
			local sweepWrap = Instance.new("Frame", heroCard)
			sweepWrap.Name = "V100LightSweep"
			sweepWrap.Size = UDim2.new(1, 0, 1, 0)
			sweepWrap.BackgroundTransparency = 1
			sweepWrap.ClipsDescendants = true
			sweepWrap.ZIndex = baseZ + 1

			local beam = Instance.new("Frame", sweepWrap)
			beam.Size = UDim2.new(0.26, 0, 1.9, 0)
			beam.Position = UDim2.new(-0.4, 0, -0.45, 0)
			beam.Rotation = 22
			beam.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
			beam.BackgroundTransparency = 0.86
			beam.BorderSizePixel = 0
			beam.ZIndex = baseZ + 1

			local bGrad = Instance.new("UIGradient", beam)
			bGrad.Color = ColorSequence.new(themeObj.accent, themeObj.accent2)
			bGrad.Transparency = NumberSequence.new({
				NumberSequenceKeypoint.new(0, 1),
				NumberSequenceKeypoint.new(0.5, 0.74),
				NumberSequenceKeypoint.new(1, 1),
			})

			local swId = Z100.Anim.Register(sweepWrap, function(now)
				local prog = (now * 0.28) % 1
				beam.Position = UDim2.new(-0.45 + prog * 1.9, 0, -0.45, 0)
			end, true)
			sweepWrap:SetAttribute("AnimId", swId)
		end
	end

	-- Animated Story Ring (Unseen = rotating Instagram gradient | Seen = muted | None = hidden)
	function Z100.Anim.ApplyStoryRing(avatarHolder, storyState)
		if not avatarHolder then return end
		local oldRing = avatarHolder:FindFirstChild("V100StoryRing")
		if oldRing then
			local oldId = oldRing:GetAttribute("AnimId")
			if oldId then Z100.Anim.Unregister(oldId) end
			oldRing:Destroy()
		end

		if storyState ~= "unseen" and storyState ~= "seen" then return end

		local ring = Instance.new("Frame", avatarHolder)
		ring.Name = "V100StoryRing"
		ring.Size = UDim2.new(1, 9, 1, 9)
		ring.Position = UDim2.new(0.5, 0, 0.5, 0)
		ring.AnchorPoint = Vector2.new(0.5, 0.5)
		ring.BackgroundTransparency = 1
		ring.ZIndex = (avatarHolder.ZIndex or 35) + 6
		Instance.new("UICorner", ring).CornerRadius = UDim.new(1, 0)

		local st = Instance.new("UIStroke", ring)
		st.Thickness = storyState == "unseen" and 2.6 or 1.6

		if storyState == "unseen" then
			st.Color = Color3.fromRGB(255, 255, 255)
			local grad = Instance.new("UIGradient", st)
			grad.Color = ColorSequence.new({
				ColorSequenceKeypoint.new(0.0, Color3.fromRGB(255, 200, 45)),
				ColorSequenceKeypoint.new(0.35, Color3.fromRGB(255, 45, 132)),
				ColorSequenceKeypoint.new(0.7, Color3.fromRGB(165, 50, 255)),
				ColorSequenceKeypoint.new(1.0, Color3.fromRGB(0, 232, 255)),
			})
			local id = Z100.Anim.Register(ring, function(now)
				grad.Rotation = (now * 145) % 360
			end, false)
			ring:SetAttribute("AnimId", id)
		else
			st.Color = Color3.fromRGB(115, 115, 140)
			st.Transparency = 0.42
		end
	end

	function Z100.Anim.ApplyGradientText(lbl, c1, c2)
		if not lbl then return end
		local oldGrad = lbl:FindFirstChild("V100TextGrad")
		if oldGrad then oldGrad:Destroy() end
		local oldId = lbl:GetAttribute("V100TextAnimId")
		if oldId then
			Z100.Anim.Unregister(oldId)
			lbl:SetAttribute("V100TextAnimId", nil)
		end

		lbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		local grad = Instance.new("UIGradient", lbl)
		grad.Name = "V100TextGrad"
		grad.Color = ColorSequence.new({
			ColorSequenceKeypoint.new(0, c1 or Color3.fromRGB(165, 78, 255)),
			ColorSequenceKeypoint.new(0.5, c2 or Color3.fromRGB(255, 212, 68)),
			ColorSequenceKeypoint.new(1, c1 or Color3.fromRGB(165, 78, 255)),
		})

		local id = Z100.Anim.Register(lbl, function(now)
			grad.Offset = Vector2.new(math.sin(now * 1.6) * 0.55, 0)
		end, false)
		lbl:SetAttribute("V100TextAnimId", id)
	end

	function Z100.Anim.CreateAnimatedBadge(parent, badgeKey)
		local info = Z100.Catalog.Badges[tostring(badgeKey or ""):upper()]
		if not info then return nil end

		local pill = Instance.new("Frame", parent)
		pill.Name = "Badge_" .. badgeKey
		pill.Size = UDim2.new(0, 0, 0, 18)
		pill.AutomaticSize = Enum.AutomaticSize.X
		pill.BackgroundColor3 = info.bg
		pill.ZIndex = (parent.ZIndex or 30) + 2
		Instance.new("UICorner", pill).CornerRadius = UDim.new(1, 0)

		local pad = Instance.new("UIPadding", pill)
		pad.PaddingLeft = UDim.new(0, 7)
		pad.PaddingRight = UDim.new(0, 7)

		local st = Instance.new("UIStroke", pill)
		st.Thickness = 1.1
		st.Color = Color3.fromRGB(255, 255, 255)
		local stGrad = Instance.new("UIGradient", st)
		stGrad.Color = ColorSequence.new(info.c1, info.c2)

		local lbl = Instance.new("TextLabel", pill)
		lbl.Size = UDim2.new(0, 0, 1, 0)
		lbl.AutomaticSize = Enum.AutomaticSize.X
		lbl.BackgroundTransparency = 1
		lbl.Font = Enum.Font.GothamBold
		lbl.TextSize = 9
		lbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		lbl.Text = info.label
		lbl.ZIndex = pill.ZIndex + 1

		Z100.Anim.Register(pill, function(now)
			stGrad.Rotation = (now * 110) % 360
		end, false)

		return pill
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 5 / 15 : PERSISTENT BACKEND (FIXED FOLLOW GRAPH, STORE & ADMIN)
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local Nodes = Z100.Nodes
	local State = Z100.State
	local Util = Z100.Util
	local DB = Z100.DB

	local rateTimestamps = {
		follow = 0,
		profile = 0,
		ticket = 0,
		report = 0,
	}

	local function checkRate(bucket, cooldownSec)
		if Util.IsAdmin() then return true, 0 end
		local now = os.clock()
		local prev = rateTimestamps[bucket] or 0
		if now - prev < cooldownSec then
			return false, math.ceil(cooldownSec - (now - prev))
		end
		rateTimestamps[bucket] = now
		return true, 0
	end

	-- Normalizes Firebase graph tables (handles both legacy timestamps & V100.6 { uid, t } objects)
	local function normalizeGraphTable(raw)
		local out = {}
		if type(raw) ~= "table" then return out end
		for k, v in pairs(raw) do
			if v ~= nil and v ~= false then
				local kStr = nil
				if type(v) == "table" and v.uid then
					kStr = Util.NormalizeUid(v.uid)
				end
				if not kStr then
					kStr = Util.NormalizeUid(k)
				end
				if kStr then
					if type(v) == "table" then
						out[kStr] = tonumber(v.t) or Util.Now()
					else
						out[kStr] = tonumber(v) or Util.Now()
					end
				end
			end
		end
		return out
	end

	-- Safe Firebase key prefix ("u_" prevents Firebase numeric array coercion permanently!)
	local function graphKey(uidStr)
		return "u_" .. tostring(uidStr)
	end

	-- ===================================================================== --
	-- [SECTION A : STORE CONFIG & STRICT PRICING ENGINE (Rs.300 / Rs.799 / Rs.1500)]
	-- ===================================================================== --
	function Z100.Backend.FetchStoreConfig()
		local raw = DB.Get(Nodes.StoreConfig)
		if type(raw) == "table" then
			local cfg = State.StoreConfig
			if tonumber(raw.decorationPriceINR) then
				cfg.decorationPriceINR = math.max(1, math.floor(tonumber(raw.decorationPriceINR)))
			end
			if tonumber(raw.themePriceINR) then
				cfg.themePriceINR = math.max(1, math.floor(tonumber(raw.themePriceINR)))
			end
			if tonumber(raw.bundlePriceINR) then
				cfg.bundlePriceINR = math.max(1, math.floor(tonumber(raw.bundlePriceINR)))
			end
			local bcPrice = tonumber(raw.broadcastPassPriceINR) or tonumber(raw.musicPassPriceINR)
			if bcPrice then
				cfg.broadcastPassPriceINR = math.max(1, math.floor(bcPrice))
			end
			if type(raw.discordContact) == "string" and raw.discordContact ~= "" then
				cfg.discordContact = raw.discordContact
			end
			if type(raw.discordServer) == "string" and raw.discordServer ~= "" then
				cfg.discordServer = raw.discordServer
			end
			if type(raw.discordURL) == "string" then
				cfg.discordURL = raw.discordURL
			end
			cfg.disabledDecorations = type(raw.disabledDecorations) == "table" and raw.disabledDecorations or {}
			cfg.disabledThemes = type(raw.disabledThemes) == "table" and raw.disabledThemes or {}
			cfg.priceOverrides = type(raw.priceOverrides) == "table" and raw.priceOverrides or {}
		end
		return State.StoreConfig
	end

	function Z100.Backend.GetBundlePrice()
		return math.max(1, tonumber(State.StoreConfig.bundlePriceINR) or Z100.Config.Store.BundlePriceINR or 799)
	end

	function Z100.Backend.GetBroadcastPassPrice()
		return math.max(1, tonumber(State.StoreConfig.broadcastPassPriceINR) or Z100.Config.Store.BroadcastPassPriceINR or 1500)
	end

	function Z100.Backend.GetMusicPassPrice()
		return Z100.Backend.GetBroadcastPassPrice()
	end

	function Z100.Backend.GetDecorationPrice(decorId)
		local ov = State.StoreConfig.priceOverrides
		if type(ov) == "table" and tonumber(ov["dec_" .. tostring(decorId)]) then
			return math.max(1, math.floor(tonumber(ov["dec_" .. tostring(decorId)])))
		end
		return math.max(1, tonumber(State.StoreConfig.decorationPriceINR) or Z100.Config.Store.DecorationPriceINR or 300)
	end

	function Z100.Backend.GetThemePrice(themeId)
		local ov = State.StoreConfig.priceOverrides
		if type(ov) == "table" and tonumber(ov["thm_" .. tostring(themeId)]) then
			return math.max(1, math.floor(tonumber(ov["thm_" .. tostring(themeId)])))
		end
		return math.max(1, tonumber(State.StoreConfig.themePriceINR) or Z100.Config.Store.ThemePriceINR or 300)
	end

	function Z100.Backend.IsDecorationEnabled(decorId)
		local dis = State.StoreConfig.disabledDecorations
		return not (type(dis) == "table" and dis[decorId] == true)
	end

	function Z100.Backend.IsThemeEnabled(themeId)
		local dis = State.StoreConfig.disabledThemes
		return not (type(dis) == "table" and dis[themeId] == true)
	end

	-- ===================================================================== --
	-- [SECTION B : ENTITLEMENTS (MUSIC STUDIO FREE | BROADCAST Rs.1500 | VIP Rs.799)]
	-- ===================================================================== --
	function Z100.Backend.EmptyEntitlement()
		return {
			cosmeticsBundle = false,
			broadcastMusicPass = false,
			musicStudioPass = false,
			ownedDecorations = {},
			ownedThemes = {},
			badges = {},
			grantedBy = "",
			grantedAt = 0,
			history = {},
		}
	end

	function Z100.Backend.FetchEntitlements(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return Z100.Backend.EmptyEntitlement() end

		if not forceRefresh and State.Entitlements[uidStr] then
			return State.Entitlements[uidStr]
		end

		local raw = DB.Get(Nodes.Entitlements .. "/" .. uidStr)
		local ent = Z100.Backend.EmptyEntitlement()
		if type(raw) == "table" then
			ent.cosmeticsBundle = raw.cosmeticsBundle == true
			ent.broadcastMusicPass = (raw.broadcastMusicPass == true) or (raw.musicStudioPass == true)
			ent.musicStudioPass = ent.broadcastMusicPass
			ent.ownedDecorations = type(raw.ownedDecorations) == "table" and raw.ownedDecorations or {}
			ent.ownedThemes = type(raw.ownedThemes) == "table" and raw.ownedThemes or {}
			ent.badges = type(raw.badges) == "table" and raw.badges or {}
			ent.grantedBy = tostring(raw.grantedBy or "")
			ent.grantedAt = tonumber(raw.grantedAt) or 0
			ent.history = type(raw.history) == "table" and raw.history or {}
		end

		if Util.IsAdmin(uidStr, "") then
			ent.cosmeticsBundle = true
			ent.broadcastMusicPass = true
			ent.musicStudioPass = true
		end

		State.Entitlements[uidStr] = ent
		return ent
	end

	function Z100.Backend.HasCosmeticsBundle(uid)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr, "") then return true end
		local ent = State.Entitlements[uidStr]
		return type(ent) == "table" and ent.cosmeticsBundle == true
	end

	-- Online Music Studio & Story Music are 100% FREE for all users!
	function Z100.Backend.HasMusicStudioPass(_uid)
		return true
	end

	-- Server Broadcast Music (Radio DJ) requires Rs.1500 Pass or Admin!
	function Z100.Backend.HasBroadcastMusicPass(uid)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Util.IsAdmin(uidStr, "") then return true end
		local ent = State.Entitlements[uidStr]
		return type(ent) == "table" and (ent.broadcastMusicPass == true or ent.musicStudioPass == true)
	end

	function Z100.Backend.OwnsDecoration(uid, decorId)
		if not decorId or decorId == "" or decorId == "none" then return true end
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Z100.Backend.HasCosmeticsBundle(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		return type(ent) == "table" and type(ent.ownedDecorations) == "table" and ent.ownedDecorations[decorId] == true
	end

	function Z100.Backend.OwnsTheme(uid, themeId)
		if not themeId or themeId == "" or themeId == "default_base" then return true end
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		if Z100.Backend.HasCosmeticsBundle(uidStr) then return true end
		local ent = State.Entitlements[uidStr]
		return type(ent) == "table" and type(ent.ownedThemes) == "table" and ent.ownedThemes[themeId] == true
	end

	-- ===================================================================== --
	-- [SECTION C : PROFILES PERSISTENCE & VALIDATION]
	-- ===================================================================== --
	function Z100.Backend.DefaultPrivacy()
		return {
			isPrivate = false,
			allowFollows = true,
			hideLists = false,
			dmPermission = "Everyone",
			storyPrivacy = "Public",
		}
	end

	function Z100.Backend.BuildDefaultProfile(uidStr, username, displayName)
		local acc = Util.GetAccountByUid(uidStr)
		local uName = (username and username ~= "") and username or acc.Username
		local dName = (displayName and displayName ~= "") and displayName or acc.DisplayName
		return {
			uid = uidStr,
			username = uName,
			displayName = dName,
			customAvatar = "",
			bio = "",
			theme = "default_base",
			decoration = "none",
			badges = {},
			privacy = Z100.Backend.DefaultPrivacy(),
			createdAt = Util.Now(),
			updatedAt = Util.Now(),
		}
	end

	function Z100.Backend.NormalizeProfile(uidStr, raw)
		local base = Z100.Backend.BuildDefaultProfile(uidStr)
		local ent = Z100.Backend.FetchEntitlements(uidStr, false)
		local tbl = type(raw) == "table" and raw or {}

		local themeId = tostring(tbl.theme or "default_base")
		local decorId = tostring(tbl.decoration or "none")

		if themeId ~= "default_base" and not Z100.Backend.OwnsTheme(uidStr, themeId) then
			themeId = "default_base"
		end
		if decorId ~= "none" and not Z100.Backend.OwnsDecoration(uidStr, decorId) then
			decorId = "none"
		end

		local prof = {
			uid = uidStr,
			username = (type(tbl.username) == "string" and tbl.username ~= "") and tbl.username or base.username,
			displayName = (type(tbl.displayName) == "string" and tbl.displayName ~= "") and tbl.displayName or base.displayName,
			customAvatar = type(tbl.customAvatar) == "string" and tbl.customAvatar or "",
			bio = type(tbl.bio) == "string" and tbl.bio or "",
			theme = themeId,
			decoration = decorId,
			badges = {},
			privacy = Z100.Backend.DefaultPrivacy(),
			createdAt = tonumber(tbl.createdAt) or base.createdAt,
			updatedAt = tonumber(tbl.updatedAt) or Util.Now(),
		}

		local seenB = {}
		local function pushBadge(key)
			local k = tostring(key or ""):upper()
			if Z100.Catalog.Badges[k] and not seenB[k] then
				seenB[k] = true
				table.insert(prof.badges, k)
			end
		end

		if Util.IsAdmin(uidStr, prof.username) then
			pushBadge("CREATOR"); pushBadge("VIP"); pushBadge("LEGEND"); pushBadge("OG")
		end
		if ent.cosmeticsBundle then
			pushBadge("VIP"); pushBadge("ELITE")
		end
		if ent.broadcastMusicPass then
			pushBadge("RADIO")
		end
		if type(ent.badges) == "table" then
			for k, v in pairs(ent.badges) do
				if type(k) == "number" and type(v) == "string" then
					pushBadge(v)
				elseif v == true then
					pushBadge(k)
				end
			end
		end

		if type(tbl.privacy) == "table" then
			prof.privacy.isPrivate = tbl.privacy.isPrivate == true
			prof.privacy.allowFollows = tbl.privacy.allowFollows ~= false
			prof.privacy.hideLists = tbl.privacy.hideLists == true
			local dmP = tostring(tbl.privacy.dmPermission or "Everyone")
			if dmP == "Everyone" or dmP == "Followers" or dmP == "Mutuals" or dmP == "None" then
				prof.privacy.dmPermission = dmP
			end
			local stP = tostring(tbl.privacy.storyPrivacy or "Public")
			if stP == "Public" or stP == "Followers" or stP == "Private" then
				prof.privacy.storyPrivacy = stP
			end
		end

		Util.RegisterAccount(prof.username, prof.displayName, tonumber(uidStr) or 1)
		return prof
	end

	function Z100.Backend.FetchProfile(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return nil end

		if not forceRefresh and State.Profiles[uidStr] then
			return State.Profiles[uidStr]
		end

		Z100.Backend.FetchEntitlements(uidStr, forceRefresh == true)
		local raw = DB.Get(Nodes.Profiles .. "/" .. uidStr)
		local prof = Z100.Backend.NormalizeProfile(uidStr, raw)
		State.Profiles[uidStr] = prof

		if uidStr == Z100.MyUid then
			if type(raw) ~= "table" then
				prof.username = Z100.MyName
				prof.displayName = Z100.Player.DisplayName
				State.Profiles[uidStr] = prof
				DB.PutAsync(Nodes.Profiles .. "/" .. uidStr, prof)
			end
			DB.PutAsync(Nodes.UserIndex .. "/" .. Z100.MyNameLower, {
				uid = uidStr,
				username = Z100.MyName,
				displayName = prof.displayName,
				updatedAt = Util.Now(),
			})
		end
		return prof
	end

	function Z100.Backend.SaveMyProfile(updates)
		local okRate, waitSec = checkRate("profile", 1.0)
		if not okRate then
			return false, "Please wait " .. tostring(waitSec) .. "s before saving again."
		end

		local myUid = Z100.MyUid
		local current = Z100.Backend.FetchProfile(myUid, false)
		if not current then return false, "Could not load your profile." end

		Z100.Backend.FetchEntitlements(myUid, true)

		if type(updates.displayName) == "string" then
			local clean = updates.displayName:gsub("^%s+", ""):gsub("%s+$", ""):sub(1, Z100.Config.Limits.DisplayNameMax)
			if clean ~= "" then current.displayName = clean end
		end

		if type(updates.bio) == "string" then
			current.bio = updates.bio:gsub("[\r\n]+", " "):sub(1, Z100.Config.Limits.BioMax)
		end

		if type(updates.customAvatar) == "string" then
			local av = updates.customAvatar:gsub("^%s+", ""):gsub("%s+$", ""):sub(1, 240)
			if av == "" or av:match("^%d+$") or av:match("^rbxassetid://%d+$") or av:match("^rbxthumb://") or av:match("^https?://") then
				current.customAvatar = av
			else
				return false, "Invalid image format. Use a Roblox Asset ID or direct image URL."
			end
		end

		if type(updates.theme) == "string" then
			local tId = updates.theme
			if tId ~= "default_base" then
				if not Z100.Catalog.ProfileThemeMap[tId] then
					return false, "Unknown profile theme."
				end
				if not Z100.Backend.IsThemeEnabled(tId) then
					return false, "This theme is currently disabled by Admin."
				end
				if not Z100.Backend.OwnsTheme(myUid, tId) then
					return false, "Theme locked! Purchase for Rs." .. tostring(Z100.Backend.GetThemePrice(tId)) .. " in Paid Store."
				end
			end
			current.theme = tId
		end

		if type(updates.decoration) == "string" then
			local dId = updates.decoration
			if dId ~= "none" then
				if not Z100.Catalog.DecorationMap[dId] then
					return false, "Unknown avatar decoration."
				end
				if not Z100.Backend.IsDecorationEnabled(dId) then
					return false, "This decoration is currently disabled by Admin."
				end
				if not Z100.Backend.OwnsDecoration(myUid, dId) then
					return false, "Decoration locked! Purchase for Rs." .. tostring(Z100.Backend.GetDecorationPrice(dId)) .. " in Paid Store."
				end
			end
			current.decoration = dId
		end

		if type(updates.privacy) == "table" then
			local pr = updates.privacy
			if pr.isPrivate ~= nil then current.privacy.isPrivate = pr.isPrivate == true end
			if pr.allowFollows ~= nil then current.privacy.allowFollows = pr.allowFollows == true end
			if pr.hideLists ~= nil then current.privacy.hideLists = pr.hideLists == true end
			if pr.dmPermission == "Everyone" or pr.dmPermission == "Followers" or pr.dmPermission == "Mutuals" or pr.dmPermission == "None" then
				current.privacy.dmPermission = pr.dmPermission
			end
			if pr.storyPrivacy == "Public" or pr.storyPrivacy == "Followers" or pr.storyPrivacy == "Private" then
				current.privacy.storyPrivacy = pr.storyPrivacy
			end
		end

		current.username = Z100.MyName
		current.updatedAt = Util.Now()
		State.Profiles[myUid] = current

		local ok, errMsg = DB.Put(Nodes.Profiles .. "/" .. myUid, current)
		if not ok then
			return false, errMsg or "Failed to save profile to database."
		end

		DB.PutAsync(Nodes.UserIndex .. "/" .. Z100.MyNameLower, {
			uid = myUid,
			username = Z100.MyName,
			displayName = current.displayName,
			updatedAt = current.updatedAt,
		})

		return true, "Profile changes saved permanently!"
	end

	-- ===================================================================== --
	-- [SECTION D : PRESENCE, NOTIFICATIONS, BLOCKS & ROCK-SOLID FOLLOW GRAPH]
	-- ===================================================================== --
	function Z100.Backend.HeartbeatPresence()
		local ts = Util.Now()
		State.Presence[Z100.MyUid] = { online = true, lastSeen = ts, jobId = State.JobId }
		DB.PutAsync(Nodes.Presence .. "/" .. Z100.MyUid, {
			online = true,
			lastSeen = ts,
			username = Z100.MyName,
			displayName = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName,
			jobId = State.JobId,
		})
	end

	function Z100.Backend.FetchPresence(uid)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return false, 0 end
		if Players:GetPlayerByUserId(tonumber(uidStr)) then
			State.Presence[uidStr] = { online = true, lastSeen = Util.Now() }
			return true, Util.Now()
		end
		local raw = DB.Get(Nodes.Presence .. "/" .. uidStr)
		if type(raw) == "table" then
			local ls = tonumber(raw.lastSeen) or 0
			local on = (raw.online == true) and ((Util.Now() - ls) <= 80)
			State.Presence[uidStr] = { online = on, lastSeen = ls }
			return on, ls
		end
		State.Presence[uidStr] = { online = false, lastSeen = 0 }
		return false, 0
	end

	function Z100.Backend.IsOnlineCached(uid)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return false end
		if Players:GetPlayerByUserId(tonumber(uidStr)) then return true end
		local p = State.Presence[uidStr]
		return p ~= nil and p.online == true and (Util.Now() - (p.lastSeen or 0)) <= 80
	end

	function Z100.Backend.PushNotif(targetUid, nType, title, msg, fromUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return end
		local ts = Util.Now()
		local nId = "N_" .. tostring(ts) .. "_" .. tostring(math.random(1000, 9999))
		DB.PutAsync(Nodes.Notifs .. "/" .. tUid .. "/" .. nId, {
			id = nId,
			type = tostring(nType or "social"),
			title = tostring(title or "Notification"):sub(1, 80),
			message = tostring(msg or ""):sub(1, 180),
			fromUid = Util.NormalizeUid(fromUid) or Z100.MyUid,
			read = false,
			timestamp = ts,
		})
	end

	local function shouldShowToastForNotif(nType)
		local prefs = State.Prefs
		if nType == "follow" or nType == "follow_request" or nType == "request_accepted" then
			return prefs.NotifyFollows ~= false
		elseif nType == "story_reaction" or nType == "story_reply" then
			return prefs.NotifyStories ~= false
		elseif nType == "new_message" then
			return prefs.NotifyMessages ~= false
		end
		return true
	end

	function Z100.Backend.FetchMyNotifs(silentInitial)
		local raw = DB.Get(Nodes.Notifs .. "/" .. Z100.MyUid)
		if type(raw) ~= "table" then return State.Notifs end

		local list, unread = {}, 0
		for nId, item in pairs(raw) do
			if type(item) == "table" and item.title then
				item.id = item.id or nId
				table.insert(list, item)
				if item.read ~= true then unread = unread + 1 end
				if not State.SeenNotifIds[item.id] then
					State.SeenNotifIds[item.id] = true
					if not silentInitial and item.read ~= true and shouldShowToastForNotif(item.type) and Z100.UI.ShowToast then
						local p = Z100.Theme.Get()
						local col = (item.type == "purchase_approved") and p.Gold or p.Accent
						Z100.UI.ShowToast(item.title, item.message, col, item.fromUid, function()
							if Z100.Router.Navigate then
								Z100.Router.Navigate("Notifications")
							end
						end)
					end
				end
			end
		end

		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		while #list > 50 do
			local old = table.remove(list)
			if old and old.id then
				DB.DeleteAsync(Nodes.Notifs .. "/" .. Z100.MyUid .. "/" .. old.id)
			end
		end

		State.Notifs = list
		State.UnreadNotifs = unread
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
		return list
	end

	function Z100.Backend.MarkNotifRead(notifId)
		if not notifId then return end
		for _, item in ipairs(State.Notifs) do
			if item.id == notifId and item.read ~= true then
				item.read = true
				DB.PutAsync(Nodes.Notifs .. "/" .. Z100.MyUid .. "/" .. notifId .. "/read", true)
				State.UnreadNotifs = math.max(0, (State.UnreadNotifs or 1) - 1)
				if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
				break
			end
		end
	end

	function Z100.Backend.MarkAllNotifsRead()
		for _, item in ipairs(State.Notifs) do
			if item.read ~= true and item.id then
				item.read = true
				DB.PutAsync(Nodes.Notifs .. "/" .. Z100.MyUid .. "/" .. item.id .. "/read", true)
			end
		end
		State.UnreadNotifs = 0
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
	end

	function Z100.Backend.FetchMyBlocks()
		local raw = DB.Get(Nodes.Blocks .. "/" .. Z100.MyUid)
		State.Blocks = normalizeGraphTable(raw)
		return State.Blocks
	end

	function Z100.Backend.IsBlocked(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		return tUid ~= nil and (State.Blocks[tUid] ~= nil and State.Blocks[tUid] ~= false)
	end

	function Z100.Backend.IsBlockedBy(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false end
		if State.BlockedBy[tUid] ~= nil then return State.BlockedBy[tUid] == true end
		local res = DB.Get(Nodes.Blocks .. "/" .. tUid .. "/" .. Z100.MyUid)
		local blocked = (res == true or res == "true" or type(res) == "table")
		State.BlockedBy[tUid] = blocked
		return blocked
	end

	function Z100.Backend.BlockUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid or tUid == Z100.MyUid then return false, "You cannot block yourself." end
		local ok, errMsg = DB.Put(Nodes.Blocks .. "/" .. Z100.MyUid .. "/" .. tUid, true)
		if not ok then return false, errMsg end
		State.Blocks[tUid] = true

		for _, kTarget in ipairs({ graphKey(tUid), tUid }) do
			DB.DeleteAsync(Nodes.Following .. "/" .. Z100.MyUid .. "/" .. kTarget)
			DB.DeleteAsync(Nodes.Followers .. "/" .. Z100.MyUid .. "/" .. kTarget)
		end
		for _, kMe in ipairs({ graphKey(Z100.MyUid), Z100.MyUid }) do
			DB.DeleteAsync(Nodes.Followers .. "/" .. tUid .. "/" .. kMe)
			DB.DeleteAsync(Nodes.Following .. "/" .. tUid .. "/" .. kMe)
		end
		DB.DeleteAsync(Nodes.FollowRequests .. "/" .. Z100.MyUid .. "/" .. tUid)
		DB.DeleteAsync(Nodes.FollowRequests .. "/" .. tUid .. "/" .. Z100.MyUid)

		if State.Following[Z100.MyUid] then State.Following[Z100.MyUid][tUid] = nil end
		if State.Followers[tUid] then State.Followers[tUid][Z100.MyUid] = nil end
		if State.Followers[Z100.MyUid] then State.Followers[Z100.MyUid][tUid] = nil end
		if State.Following[tUid] then State.Following[tUid][Z100.MyUid] = nil end
		State.Requests[tUid] = nil
		State.SentRequests[tUid] = nil

		return true, "User blocked."
	end

	function Z100.Backend.UnblockUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false, "Invalid user." end
		State.Blocks[tUid] = nil
		local ok, errMsg = DB.Delete(Nodes.Blocks .. "/" .. Z100.MyUid .. "/" .. tUid)
		return ok, ok and "User unblocked." or errMsg
	end

	-- Rock-Solid Graph Fetcher (u_ prefix + legacy fallback = 100% persistent for new & old users!)
	function Z100.Backend.FetchGraph(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return {}, {} end
		if forceRefresh or not State.Followers[uidStr] then
			local f, errF = DB.Get(Nodes.Followers .. "/" .. uidStr)
			if not errF then
				State.Followers[uidStr] = normalizeGraphTable(f)
			elseif not State.Followers[uidStr] then
				State.Followers[uidStr] = {}
			end
		end
		if forceRefresh or not State.Following[uidStr] then
			local g, errG = DB.Get(Nodes.Following .. "/" .. uidStr)
			if not errG then
				State.Following[uidStr] = normalizeGraphTable(g)
			elseif not State.Following[uidStr] then
				State.Following[uidStr] = {}
			end
		end
		return State.Followers[uidStr], State.Following[uidStr]
	end

	function Z100.Backend.FetchMyRequests()
		local raw = DB.Get(Nodes.FollowRequests .. "/" .. Z100.MyUid)
		local clean = {}
		if type(raw) == "table" then
			for k, v in pairs(raw) do
				local kStr = Util.NormalizeUid(k)
				if kStr and type(v) == "table" then
					clean[kStr] = v
				end
			end
		end
		State.Requests = clean
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
		return State.Requests
	end

	function Z100.Backend.GetFollowerCount(uid)
		local uidStr = Util.NormalizeUid(uid)
		return uidStr and Util.CountKeys(State.Followers[uidStr]) or 0
	end

	function Z100.Backend.GetFollowingCount(uid)
		local uidStr = Util.NormalizeUid(uid)
		return uidStr and Util.CountKeys(State.Following[uidStr]) or 0
	end

	function Z100.Backend.IsFollowing(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		local myF = State.Following[Z100.MyUid]
		return tUid ~= nil and type(myF) == "table" and myF[tUid] ~= nil and myF[tUid] ~= false
	end

	function Z100.Backend.IsFollowedBy(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		local myF = State.Followers[Z100.MyUid]
		return tUid ~= nil and type(myF) == "table" and myF[tUid] ~= nil and myF[tUid] ~= false
	end

	function Z100.Backend.IsMutual(targetUid)
		return Z100.Backend.IsFollowing(targetUid) and Z100.Backend.IsFollowedBy(targetUid)
	end

	function Z100.Backend.HasSentRequestTo(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false end
		if State.SentRequests[tUid] then return true end
		local raw = DB.Get(Nodes.FollowRequests .. "/" .. tUid .. "/" .. Z100.MyUid)
		if type(raw) == "table" then
			State.SentRequests[tUid] = true
			return true
		end
		return false
	end

	function Z100.Backend.FollowUser(targetUid)
		local okRate, waitSec = checkRate("follow", 0.25)
		if not okRate then return false, "Wait " .. tostring(waitSec) .. "s." end

		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false, "Invalid user ID." end
		if tUid == Z100.MyUid then return false, "You cannot follow yourself." end
		if Z100.Backend.IsBlocked(tUid) then return false, "Unblock this user before following." end
		if Z100.Backend.IsBlockedBy(tUid) then return false, "You cannot follow this account." end

		Z100.Backend.FetchGraph(Z100.MyUid, false)
		if Z100.Backend.IsFollowing(tUid) then return true, "Already following!" end

		local tProf = Z100.Backend.FetchProfile(tUid, false)
		if tProf and tProf.privacy and tProf.privacy.allowFollows == false then
			return false, "This user has disabled new followers."
		end

		local ts = Util.Now()
		local myDisp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName

		if tProf and tProf.privacy and tProf.privacy.isPrivate == true then
			if Z100.Backend.HasSentRequestTo(tUid) then return false, "Follow request already pending." end
			local ok, errMsg = DB.Put(Nodes.FollowRequests .. "/" .. tUid .. "/" .. Z100.MyUid, {
				uid = Z100.MyUid,
				username = Z100.MyName,
				displayName = myDisp,
				time = ts,
			})
			if not ok then return false, errMsg end
			State.SentRequests[tUid] = true
			Z100.Backend.PushNotif(tUid, "follow_request", "Follow Request", myDisp .. " (@" .. Z100.MyName .. ") requested to follow you.", Z100.MyUid)
			return true, "Follow request sent!"
		end

		local ok1, err1 = DB.Put(Nodes.Following .. "/" .. Z100.MyUid .. "/" .. graphKey(tUid), { uid = tUid, t = ts })
		if not ok1 then
			task.wait(0.35)
			ok1, err1 = DB.Put(Nodes.Following .. "/" .. Z100.MyUid .. "/" .. graphKey(tUid), { uid = tUid, t = ts })
		end
		if not ok1 then return false, err1 or "Failed to save follow." end

		local ok2, err2 = DB.Put(Nodes.Followers .. "/" .. tUid .. "/" .. graphKey(Z100.MyUid), { uid = Z100.MyUid, t = ts })
		if not ok2 then
			task.wait(0.35)
			ok2, err2 = DB.Put(Nodes.Followers .. "/" .. tUid .. "/" .. graphKey(Z100.MyUid), { uid = Z100.MyUid, t = ts })
		end
		if not ok2 then return false, err2 or "Failed to update follower list." end

		State.Following[Z100.MyUid] = State.Following[Z100.MyUid] or {}
		State.Following[Z100.MyUid][tUid] = ts
		State.Followers[tUid] = State.Followers[tUid] or {}
		State.Followers[tUid][Z100.MyUid] = ts

		Z100.Backend.PushNotif(tUid, "follow", "New Follower", myDisp .. " (@" .. Z100.MyName .. ") started following you!", Z100.MyUid)
		return true, "Now following!"
	end

	function Z100.Backend.UnfollowUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false, "Invalid user." end
		DB.Delete(Nodes.Following .. "/" .. Z100.MyUid .. "/" .. graphKey(tUid))
		DB.DeleteAsync(Nodes.Following .. "/" .. Z100.MyUid .. "/" .. tUid)
		DB.Delete(Nodes.Followers .. "/" .. tUid .. "/" .. graphKey(Z100.MyUid))
		DB.DeleteAsync(Nodes.Followers .. "/" .. tUid .. "/" .. Z100.MyUid)
		if State.Following[Z100.MyUid] then State.Following[Z100.MyUid][tUid] = nil end
		if State.Followers[tUid] then State.Followers[tUid][Z100.MyUid] = nil end
		return true, "Unfollowed."
	end

	function Z100.Backend.CancelFollowRequest(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false, "Invalid user." end
		DB.Delete(Nodes.FollowRequests .. "/" .. tUid .. "/" .. Z100.MyUid)
		State.SentRequests[tUid] = nil
		return true, "Follow request cancelled."
	end

	function Z100.Backend.AcceptFollowRequest(requesterUid)
		local rUid = Util.NormalizeUid(requesterUid)
		if not rUid or rUid == Z100.MyUid then return false, "Invalid requester." end
		local ts = Util.Now()
		DB.Delete(Nodes.FollowRequests .. "/" .. Z100.MyUid .. "/" .. rUid)
		DB.Put(Nodes.Followers .. "/" .. Z100.MyUid .. "/" .. graphKey(rUid), { uid = rUid, t = ts })
		DB.Put(Nodes.Following .. "/" .. rUid .. "/" .. graphKey(Z100.MyUid), { uid = Z100.MyUid, t = ts })

		State.Requests[rUid] = nil
		State.Followers[Z100.MyUid] = State.Followers[Z100.MyUid] or {}
		State.Followers[Z100.MyUid][rUid] = ts
		State.Following[rUid] = State.Following[rUid] or {}
		State.Following[rUid][Z100.MyUid] = ts

		local myDisp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName
		Z100.Backend.PushNotif(rUid, "request_accepted", "Request Accepted", myDisp .. " accepted your follow request!", Z100.MyUid)
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
		return true, "Follow request accepted!"
	end

	function Z100.Backend.DeclineFollowRequest(requesterUid)
		local rUid = Util.NormalizeUid(requesterUid)
		if not rUid then return false, "Invalid requester." end
		DB.Delete(Nodes.FollowRequests .. "/" .. Z100.MyUid .. "/" .. rUid)
		State.Requests[rUid] = nil
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
		return true, "Follow request declined."
	end

	function Z100.Backend.RemoveFollower(followerUid)
		local fUid = Util.NormalizeUid(followerUid)
		if not fUid then return false, "Invalid user." end
		DB.Delete(Nodes.Followers .. "/" .. Z100.MyUid .. "/" .. graphKey(fUid))
		DB.DeleteAsync(Nodes.Followers .. "/" .. Z100.MyUid .. "/" .. fUid)
		DB.Delete(Nodes.Following .. "/" .. fUid .. "/" .. graphKey(Z100.MyUid))
		DB.DeleteAsync(Nodes.Following .. "/" .. fUid .. "/" .. Z100.MyUid)
		if State.Followers[Z100.MyUid] then State.Followers[Z100.MyUid][fUid] = nil end
		if State.Following[fUid] then State.Following[fUid][Z100.MyUid] = nil end
		return true, "Follower removed."
	end

	function Z100.Backend.CanMessageUser(targetUid)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid or tUid == Z100.MyUid then return false, "You cannot message yourself." end
		if Z100.Backend.IsBlocked(tUid) then return false, "You blocked this user." end
		if Z100.Backend.IsBlockedBy(tUid) then return false, "You cannot message this account." end
		local prof = Z100.Backend.FetchProfile(tUid, false)
		local perm = (prof and prof.privacy and prof.privacy.dmPermission) or "Everyone"
		if perm == "None" then
			return false, "This user has disabled direct messages."
		elseif perm == "Followers" and not Z100.Backend.IsFollowing(tUid) then
			return false, "Only followers can message this user."
		elseif perm == "Mutuals" and not Z100.Backend.IsMutual(tUid) then
			return false, "Only mutual followers can message this user."
		end
		return true, "Allowed"
	end

	function Z100.Backend.ReportUser(targetUid, reason)
		local okRate, waitSec = checkRate("report", 5)
		if not okRate then return false, "Wait " .. tostring(waitSec) .. "s before submitting another report." end
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid or tUid == Z100.MyUid then return false, "Invalid target." end
		local clean = tostring(reason or "Inappropriate behavior"):gsub("^%s+", ""):gsub("%s+$", ""):sub(1, 200)
		if clean == "" then clean = "Inappropriate behavior" end
		local repId = "REP_" .. tostring(Util.Now()) .. "_" .. tostring(math.random(1000, 9999))
		return DB.Put(Nodes.Reports .. "/" .. repId, {
			id = repId,
			reporterUid = Z100.MyUid,
			reporterName = Z100.MyName,
			targetUid = tUid,
			reason = clean,
			timestamp = Util.Now(),
		})
	end

	function Z100.Backend.FetchSuggestedUsers(maxCount)
		local limit = maxCount or 8
		local seen = { [Z100.MyUid] = true }
		local results = {}

		for _, plr in ipairs(Players:GetPlayers()) do
			local uStr = tostring(plr.UserId)
			if not seen[uStr] and not Z100.Backend.IsBlocked(uStr) then
				seen[uStr] = true
				Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
				table.insert(results, {
					uid = uStr,
					username = plr.Name,
					displayName = plr.DisplayName,
					inServer = true,
				})
				if #results >= limit then return results end
			end
		end

		local rawIdx = DB.Get(Nodes.UserIndex)
		if type(rawIdx) == "table" then
			local dir = {}
			for _, u in pairs(rawIdx) do
				if type(u) == "table" and u.uid and not seen[tostring(u.uid)] and not Z100.Backend.IsBlocked(u.uid) then
					table.insert(dir, u)
				end
			end
			table.sort(dir, function(a, b) return (tonumber(a.updatedAt) or 0) > (tonumber(b.updatedAt) or 0) end)
			for _, u in ipairs(dir) do
				local uStr = tostring(u.uid)
				if not seen[uStr] then
					seen[uStr] = true
					Util.RegisterAccount(tostring(u.username or "User"), tostring(u.displayName or u.username or "User"), tonumber(uStr) or 1)
					table.insert(results, {
						uid = uStr,
						username = tostring(u.username or ("User_" .. uStr)),
						displayName = tostring(u.displayName or u.username or ("User " .. uStr)),
						inServer = false,
					})
					if #results >= limit then break end
				end
			end
		end

		return results
	end

	-- ===================================================================== --
	-- [SECTION E : PAID STORE VERIFICATION TICKETS (NO FAKE UNLOCKS)]
	-- ===================================================================== --
	function Z100.Backend.SubmitPurchaseTicket(itemType, itemId, itemName, priceINR, discordUser, note)
		local okRate, waitSec = checkRate("ticket", 6)
		if not okRate then
			return false, "Please wait " .. tostring(waitSec) .. "s before submitting another ticket."
		end

		local cleanDisc = tostring(discordUser or ""):gsub("^%s+", ""):gsub("%s+$", ""):sub(1, 50)
		if cleanDisc == "" then
			return false, "Enter your Discord username so Admin can verify your payment."
		end

		local ts = Util.Now()
		local ticketId = "PAY100_" .. Z100.MyUid .. "_" .. tostring(ts)
		local payload = {
			id = ticketId,
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName,
			itemType = tostring(itemType or "cosmetics_bundle"),
			itemId = tostring(itemId or "zayn_vip_bundle_799"),
			itemName = tostring(itemName or "ZAYN VIP Bundle"):sub(1, 64),
			priceINR = math.max(1, math.floor(tonumber(priceINR) or 799)),
			discordUser = cleanDisc,
			note = tostring(note or ""):gsub("[\r\n]+", " "):sub(1, 140),
			status = "pending_verification",
			createdAt = ts,
		}

		local ok, errMsg = DB.Put(Nodes.PurchaseTickets .. "/" .. ticketId, payload)
		if not ok then return false, errMsg end

		return true, ticketId
	end

	function Z100.Backend.FetchMyPurchaseTickets()
		local raw = DB.Get(Nodes.PurchaseTickets)
		local mine = {}
		if type(raw) == "table" then
			for id, item in pairs(raw) do
				if type(item) == "table" and tostring(item.uid) == Z100.MyUid then
					item.id = item.id or id
					table.insert(mine, item)
				end
			end
		end
		table.sort(mine, function(a, b) return (tonumber(a.createdAt) or 0) > (tonumber(b.createdAt) or 0) end)
		return mine
	end

	-- ===================================================================== --
	-- [SECTION F : AUTHORIZED OWNER ADMIN APIs & AUDIT LOGGING]
	-- ===================================================================== --
	function Z100.Backend.AdminLogAction(action, targetUid, details)
		if not Util.IsAdmin() then return end
		local ts = Util.Now()
		local logId = "ALOG_" .. tostring(ts) .. "_" .. tostring(math.random(100, 999))
		DB.PutAsync(Nodes.AdminLogs .. "/" .. logId, {
			id = logId,
			adminUid = Z100.MyUid,
			adminName = Z100.MyName,
			action = tostring(action or "admin_action"),
			targetUid = tostring(targetUid or ""),
			details = tostring(details or ""):sub(1, 160),
			timestamp = ts,
		})
	end

	function Z100.Backend.AdminFetchLogs()
		if not Util.IsAdmin() then return {} end
		local raw = DB.Get(Nodes.AdminLogs)
		local list = {}
		if type(raw) == "table" then
			for id, item in pairs(raw) do
				if type(item) == "table" and item.action then
					item.id = item.id or id
					table.insert(list, item)
				end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		return list
	end

	function Z100.Backend.AdminFetchPurchaseTickets()
		if not Util.IsAdmin() then return {} end
		local raw = DB.Get(Nodes.PurchaseTickets)
		local list = {}
		if type(raw) == "table" then
			for id, item in pairs(raw) do
				if type(item) == "table" and item.uid then
					item.id = item.id or id
					table.insert(list, item)
				end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.createdAt) or 0) > (tonumber(b.createdAt) or 0) end)
		return list
	end

	function Z100.Backend.AdminSaveEntitlement(targetUid, ent, logAction)
		if not Util.IsAdmin() then return false, "Unauthorized: Admin only." end
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false, "Invalid target UID." end

		ent.grantedBy = Z100.MyName
		ent.grantedAt = Util.Now()
		ent.history = type(ent.history) == "table" and ent.history or {}
		table.insert(ent.history, 1, {
			action = tostring(logAction or "update"),
			by = Z100.MyName,
			at = ent.grantedAt,
		})
		while #ent.history > 15 do table.remove(ent.history) end

		local ok, errMsg = DB.Put(Nodes.Entitlements .. "/" .. tUid, ent)
		if not ok then return false, errMsg end

		State.Entitlements[tUid] = ent
		Z100.Backend.AdminLogAction(logAction, tUid, "Entitlement updated by @" .. Z100.MyName)
		return true, "Updated entitlements for UID " .. tUid
	end

	function Z100.Backend.AdminSetCosmeticsBundle(targetUid, grantBool)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false, "Invalid User ID." end
		local ent = Z100.Backend.FetchEntitlements(tUid, true)
		ent.cosmeticsBundle = grantBool == true
		ent.badges.VIP = grantBool == true
		ent.badges.ELITE = grantBool == true
		local ok, msg = Z100.Backend.AdminSaveEntitlement(tUid, ent, grantBool and "grant_bundle_799" or "revoke_bundle_799")
		if ok then
			Z100.Backend.PushNotif(
				tUid,
				"purchase_approved",
				grantBool and "Rs.799 VIP COSMETICS BUNDLE UNLOCKED!" or "VIP Bundle Revoked",
				grantBool and "Payment verified! All 16 VIP Avatar Decorations & 15 Profile Themes unlocked permanently." or "Your VIP Cosmetics Bundle was revoked by Admin.",
				Z100.MyUid
			)
		end
		return ok, msg
	end

	function Z100.Backend.AdminSetBroadcastPass(targetUid, grantBool)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid then return false, "Invalid User ID." end
		local ent = Z100.Backend.FetchEntitlements(tUid, true)
		ent.broadcastMusicPass = grantBool == true
		ent.musicStudioPass = grantBool == true
		ent.badges.RADIO = grantBool == true
		local ok, msg = Z100.Backend.AdminSaveEntitlement(tUid, ent, grantBool and "grant_broadcast_1500" or "revoke_broadcast_1500")
		if ok then
			Z100.Backend.PushNotif(
				tUid,
				"purchase_approved",
				grantBool and "Rs.1500 BROADCAST MUSIC PASS UNLOCKED!" or "Broadcast Pass Revoked",
				grantBool and "Payment verified! You can now broadcast live YouTube music to your server!" or "Your Broadcast Music Pass was revoked by Admin.",
				Z100.MyUid
			)
		end
		return ok, msg
	end

	Z100.Backend.AdminSetMusicStudioPass = Z100.Backend.AdminSetBroadcastPass

	function Z100.Backend.AdminSetSingleItem(targetUid, itemType, itemId, grantBool)
		local tUid = Util.NormalizeUid(targetUid)
		if not tUid or not itemId or itemId == "" then return false, "Invalid User ID or Item ID." end
		local ent = Z100.Backend.FetchEntitlements(tUid, true)
		if itemType == "decoration" then
			ent.ownedDecorations[itemId] = grantBool and true or nil
		elseif itemType == "theme" then
			ent.ownedThemes[itemId] = grantBool and true or nil
		elseif itemType == "badge" then
			ent.badges[tostring(itemId):upper()] = grantBool and true or nil
		else
			return false, "Invalid item type (decoration / theme / badge)."
		end
		local ok, msg = Z100.Backend.AdminSaveEntitlement(tUid, ent, (grantBool and "grant_" or "revoke_") .. itemType .. ":" .. itemId)
		if ok and grantBool then
			Z100.Backend.PushNotif(tUid, "purchase_approved", "Cosmetic Unlocked!", "Admin granted you " .. itemId .. " (" .. itemType .. ").", Z100.MyUid)
		end
		return ok, msg
	end

	function Z100.Backend.AdminVerifyTicket(ticketObj, approveBool)
		if not Util.IsAdmin() then return false, "Admin only." end
		if type(ticketObj) ~= "table" or not ticketObj.id or not ticketObj.uid then
			return false, "Invalid ticket."
		end

		if approveBool then
			local ok, msg
			if ticketObj.itemType == "cosmetics_bundle" then
				ok, msg = Z100.Backend.AdminSetCosmeticsBundle(ticketObj.uid, true)
			elseif ticketObj.itemType == "broadcast_music" or ticketObj.itemType == "music_studio" then
				ok, msg = Z100.Backend.AdminSetBroadcastPass(ticketObj.uid, true)
			elseif ticketObj.itemType == "decoration" or ticketObj.itemType == "theme" then
				ok, msg = Z100.Backend.AdminSetSingleItem(ticketObj.uid, ticketObj.itemType, ticketObj.itemId, true)
			else
				return false, "Unknown ticket itemType."
			end
			if not ok then return false, msg end

			DB.Put(Nodes.PurchaseTickets .. "/" .. ticketObj.id .. "/status", '"approved"')
			DB.PutAsync(Nodes.PurchaseTickets .. "/" .. ticketObj.id .. "/verifiedBy", '"' .. Z100.MyName .. '"')
			Z100.Backend.AdminLogAction("approve_ticket", ticketObj.uid, ticketObj.id .. " (" .. tostring(ticketObj.itemName) .. ")")
			return true, "Approved & unlocked for @" .. tostring(ticketObj.username)
		else
			DB.Put(Nodes.PurchaseTickets .. "/" .. ticketObj.id .. "/status", '"rejected"')
			DB.PutAsync(Nodes.PurchaseTickets .. "/" .. ticketObj.id .. "/verifiedBy", '"' .. Z100.MyName .. '"')
			Z100.Backend.PushNotif(ticketObj.uid, "purchase_rejected", "Ticket Rejected", "Ticket " .. ticketObj.id .. " could not be verified. Contact @" .. State.StoreConfig.discordContact .. " on Discord.", Z100.MyUid)
			Z100.Backend.AdminLogAction("reject_ticket", ticketObj.uid, ticketObj.id)
			return true, "Ticket marked rejected."
		end
	end

	function Z100.Backend.AdminSaveStoreConfig()
		if not Util.IsAdmin() then return false, "Admin only." end
		local ok, err = DB.Put(Nodes.StoreConfig, State.StoreConfig)
		if ok then
			Z100.Backend.AdminLogAction("update_store_config", Z100.MyUid, "Updated store pricing/config")
		end
		return ok, err
	end

	function Z100.Backend.AdminFetchUsersList()
		if not Util.IsAdmin() then return {} end
		local raw = DB.Get(Nodes.UserIndex)
		local list = {}
		if type(raw) == "table" then
			for _, u in pairs(raw) do
				if type(u) == "table" and u.uid then
					table.insert(list, u)
				end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.updatedAt) or 0) > (tonumber(b.updatedAt) or 0) end)
		return list
	end

	function Z100.Backend.AdminFetchUserReports()
		if not Util.IsAdmin() then return {} end
		local raw = DB.Get(Nodes.Reports)
		local list = {}
		if type(raw) == "table" then
			for id, r in pairs(raw) do
				if type(r) == "table" and r.targetUid then
					r.id = r.id or id
					table.insert(list, r)
				end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		return list
	end

	function Z100.Backend.AdminDismissUserReport(repId)
		if not Util.IsAdmin() or not repId then return false, "Unauthorized." end
		local ok, err = DB.Delete(Nodes.Reports .. "/" .. tostring(repId))
		if ok then Z100.Backend.AdminLogAction("dismiss_user_report", "", tostring(repId)) end
		return ok, ok and "Report dismissed." or err
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 6 / 15 : 24H STORIES, INNERTUBE MUSIC ENGINE & SAME-SERVER RADIO
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local HttpService = Z100.Services.Http
	local SoundService = Z100.Services.Sound
	local Nodes = Z100.Nodes
	local State = Z100.State
	local Util = Z100.Util
	local DB = Z100.DB

	local storyPublishClock = 0

	-- ===================================================================== --
	-- [SECTION A : 24-HOUR PHOTO STORIES BACKEND + INSTANT AUDIO PRE-CACHE]
	-- ===================================================================== --
	Z100.Stories.Backgrounds = {
		{ id = "obsidian",   name = "Obsidian",   c1 = Color3.fromRGB(10, 10, 18), c2 = Color3.fromRGB(38, 16, 70) },
		{ id = "royal_gold", name = "Royal Gold", c1 = Color3.fromRGB(18, 14, 8),  c2 = Color3.fromRGB(78, 54, 12) },
		{ id = "cyber_neon", name = "Cyber Neon", c1 = Color3.fromRGB(10, 8, 30),  c2 = Color3.fromRGB(72, 12, 76) },
		{ id = "crimson",    name = "Crimson",    c1 = Color3.fromRGB(24, 6, 10),  c2 = Color3.fromRGB(90, 18, 22) },
		{ id = "ocean_glow", name = "Ocean",      c1 = Color3.fromRGB(6, 16, 36),  c2 = Color3.fromRGB(12, 68, 112) },
		{ id = "emerald",    name = "Emerald",    c1 = Color3.fromRGB(6, 22, 14),  c2 = Color3.fromRGB(14, 74, 44) },
	}

	Z100.Stories.BackgroundMap = {}
	for _, bg in ipairs(Z100.Stories.Backgrounds) do
		Z100.Stories.BackgroundMap[bg.id] = bg
	end

	-- 100% Roblox-safe text badges/tags for Story Stickers (Zero □ boxes)
	Z100.Stories.QuickStickers = { "", "HOT", "VIP", "TOP", "LIVE", "OG", "NEW", "VIBE", "PRO", "GG", "100", "MUSIC" }
	Z100.Stories.DraftMusic = nil

	function Z100.Stories.SetDraftMusic(trackObj)
		if type(trackObj) == "table" and tostring(trackObj.videoId or "") ~= "" then
			Z100.Stories.DraftMusic = {
				videoId = tostring(trackObj.videoId),
				title = tostring(trackObj.title or "Online Track"):sub(1, 64),
				artist = tostring(trackObj.artist or "YouTube Music"):sub(1, 44),
				duration = tonumber(trackObj.duration) or 0,
				thumbnail = tostring(trackObj.thumbnail or ""),
				mp3Url = tostring(trackObj.mp3Url or ""),
				startTime = math.max(0, tonumber(trackObj.startTime) or 0),
				volume = math.clamp(tonumber(trackObj.volume) or 0.7, 0, 1),
			}
		else
			Z100.Stories.DraftMusic = nil
		end
	end

	-- Background pre-cache so Story Music plays INSTANTLY on tap!
	function Z100.Stories.PrefetchStoryAudio(storiesList)
		if type(storiesList) ~= "table" then return end
		if State.Prefs.MuteAllAudio or not State.Prefs.StoryAudioEnabled then return end
		for _, st in ipairs(storiesList) do
			if type(st) == "table" and type(st.music) == "table" and tostring(st.music.videoId or "") ~= "" then
				local vid = tostring(st.music.videoId)
				if not State.PrefetchedAudio[vid] and not Util.GetCachedAudioAsset(vid) then
					State.PrefetchedAudio[vid] = true
					task.spawn(function()
						if Z100.Music.PrefetchTrack then
							Z100.Music.PrefetchTrack(st.music)
						end
					end)
				end
			end
		end
	end

	function Z100.Backend.CanViewStory(story)
		if type(story) ~= "table" or not story.ownerUid then return false end
		local ownerUid = tostring(story.ownerUid)
		if ownerUid == Z100.MyUid or Util.IsAdmin() then return true end
		if Z100.Backend.IsBlocked(ownerUid) or Z100.Backend.IsBlockedBy(ownerUid) then return false end
		local priv = tostring(story.privacy or "Public")
		if priv == "Private" then return false end
		if priv == "Followers" then return Z100.Backend.IsFollowing(ownerUid) end
		return true
	end

	function Z100.Backend.FetchUserStories(uid, forceRefresh)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return {} end

		if not forceRefresh and State.StoriesByUid[uidStr] then
			local cached, nowTs = {}, Util.Now()
			for _, st in ipairs(State.StoriesByUid[uidStr]) do
				if (tonumber(st.expiresAt) or 0) > nowTs and Z100.Backend.CanViewStory(st) then
					table.insert(cached, st)
				end
			end
			return cached
		end

		local raw = DB.Get(Nodes.Stories .. "/" .. uidStr)
		local active, nowTs = {}, Util.Now()
		if type(raw) == "table" then
			for sId, st in pairs(raw) do
				if type(st) == "table" and st.imageRef then
					st.id = st.id or sId
					st.ownerUid = tostring(st.ownerUid or uidStr)
					local exp = tonumber(st.expiresAt) or ((tonumber(st.createdAt) or 0) + Z100.Config.Limits.StoryTTL)
					if exp <= nowTs then
						DB.DeleteAsync(Nodes.Stories .. "/" .. uidStr .. "/" .. st.id)
						DB.DeleteAsync(Nodes.StoryViews .. "/" .. st.id)
					elseif Z100.Backend.CanViewStory(st) then
						table.insert(active, st)
					end
				end
			end
		end

		table.sort(active, function(a, b) return (tonumber(a.createdAt) or 0) < (tonumber(b.createdAt) or 0) end)
		State.StoriesByUid[uidStr] = active
		Z100.Stories.PrefetchStoryAudio(active)
		return active
	end

	function Z100.Backend.GetStoryRingState(uid)
		local uidStr = Util.NormalizeUid(uid)
		if not uidStr then return "none" end
		local stories = State.StoriesByUid[uidStr]
		if type(stories) ~= "table" or #stories == 0 then return "none" end
		local nowTs, hasActive, hasUnseen = Util.Now(), false, false
		for _, st in ipairs(stories) do
			if (tonumber(st.expiresAt) or 0) > nowTs and Z100.Backend.CanViewStory(st) then
				hasActive = true
				if not State.SeenStoryIds[st.id] then
					hasUnseen = true
				end
			end
		end
		if not hasActive then return "none" end
		return hasUnseen and "unseen" or "seen"
	end

	function Z100.Backend.FetchStoriesFeed()
		Z100.Backend.FetchGraph(Z100.MyUid, false)
		local candidates = { [Z100.MyUid] = true }
		for fUid, val in pairs(State.Following[Z100.MyUid] or {}) do
			if val then candidates[tostring(fUid)] = true end
		end
		for _, plr in ipairs(Players:GetPlayers()) do
			candidates[tostring(plr.UserId)] = true
		end

		local buckets = {}
		local myStories = {}
		for uId in pairs(candidates) do
			local stList = Z100.Backend.FetchUserStories(uId, true)
			if #stList > 0 then
				if uId == Z100.MyUid then myStories = stList end
				table.insert(buckets, {
					uid = uId,
					stories = stList,
					latest = tonumber(stList[#stList].createdAt) or 0,
					ring = Z100.Backend.GetStoryRingState(uId),
				})
			end
		end

		table.sort(buckets, function(a, b)
			if a.uid == Z100.MyUid then return true end
			if b.uid == Z100.MyUid then return false end
			if a.ring ~= b.ring then return a.ring == "unseen" end
			return a.latest > b.latest
		end)
		return buckets, myStories
	end

	-- Story Music is 100% FREE for all users!
	function Z100.Backend.PublishStory(draft)
		if not Util.IsAdmin() and (os.clock() - storyPublishClock < 4) then
			return false, "Please wait a few seconds before posting another story."
		end

		local img = tostring(draft.imageRef or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if img == "" then
			return false, "Add a photo (Roblox Image Asset ID or direct image URL) first."
		end
		if not (img:match("^%d+$") or img:match("^rbxassetid://%d+$") or img:match("^rbxthumb://") or img:match("^https?://")) then
			return false, "Unsupported image format. Use a numeric Asset ID or direct image URL."
		end

		local musicData = nil
		if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
			musicData = {
				videoId = tostring(draft.music.videoId),
				title = tostring(draft.music.title or "Online Track"):sub(1, 64),
				artist = tostring(draft.music.artist or "YouTube Music"):sub(1, 44),
				duration = tonumber(draft.music.duration) or 0,
				thumbnail = tostring(draft.music.thumbnail or ""):sub(1, 220),
				startTime = math.max(0, tonumber(draft.music.startTime) or 0),
				volume = math.clamp(tonumber(draft.music.volume) or 0.7, 0, 1),
			}
		end

		local ts = Util.Now()
		local sId = "ST100_" .. Z100.MyUid .. "_" .. tostring(ts) .. "_" .. tostring(math.random(100, 999))
		local priv = tostring(draft.privacy or "Public")
		if priv ~= "Public" and priv ~= "Followers" and priv ~= "Private" then priv = "Public" end

		local myDisp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName
		local storyObj = {
			id = sId,
			ownerUid = Z100.MyUid,
			ownerName = Z100.MyName,
			ownerDisplay = myDisp,
			imageRef = img:sub(1, 240),
			caption = tostring(draft.caption or ""):gsub("[\r\n]+", " "):sub(1, Z100.Config.Limits.StoryCaptionMax),
			overlayText = tostring(draft.overlayText or ""):gsub("[\r\n]+", " "):sub(1, Z100.Config.Limits.StoryOverlayMax),
			sticker = tostring(draft.sticker or ""):sub(1, 20),
			bgHex = tostring(draft.bgHex or "obsidian"),
			music = musicData,
			privacy = priv,
			createdAt = ts,
			expiresAt = ts + Z100.Config.Limits.StoryTTL,
			reactions = {},
		}

		local ok, errMsg = DB.Put(Nodes.Stories .. "/" .. Z100.MyUid .. "/" .. sId, storyObj)
		if not ok then return false, errMsg end

		storyPublishClock = os.clock()
		State.StoriesByUid[Z100.MyUid] = State.StoriesByUid[Z100.MyUid] or {}
		table.insert(State.StoriesByUid[Z100.MyUid], storyObj)
		return true, storyObj
	end

	function Z100.Backend.RecordStoryView(storyId)
		if not storyId or storyId == "" then return end
		State.SeenStoryIds[storyId] = true
		DB.PutAsync(Nodes.StoryViews .. "/" .. storyId .. "/" .. Z100.MyUid, {
			uid = Z100.MyUid,
			username = Z100.MyName,
			displayName = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName,
			viewedAt = Util.Now(),
		})
	end

	function Z100.Backend.FetchStoryViewers(storyId)
		local raw = DB.Get(Nodes.StoryViews .. "/" .. tostring(storyId))
		local list = {}
		if type(raw) == "table" then
			for uKey, v in pairs(raw) do
				if type(v) == "table" then
					table.insert(list, {
						uid = tostring(v.uid or uKey),
						username = tostring(v.username or "User"),
						displayName = tostring(v.displayName or v.username or "User"),
						viewedAt = tonumber(v.viewedAt) or 0,
					})
				end
			end
		end
		table.sort(list, function(a, b) return a.viewedAt > b.viewedAt end)
		return list
	end

	function Z100.Backend.ReactToStory(storyObj, emoji)
		if type(storyObj) ~= "table" or not storyObj.id then return end
		local hex = Z100.Crypto.HexEncode(emoji)
		DB.PutAsync(Nodes.Stories .. "/" .. storyObj.ownerUid .. "/" .. storyObj.id .. "/reactions/" .. hex .. "/" .. Z100.MyUid, true)
		if tostring(storyObj.ownerUid) ~= Z100.MyUid then
			local myDisp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName
			Z100.Backend.PushNotif(storyObj.ownerUid, "story_reaction", "Story Reaction", myDisp .. " reacted " .. emoji .. " to your story!", Z100.MyUid)
		end
	end

	function Z100.Backend.DeleteStory(ownerUid, storyId)
		local oUid = Util.NormalizeUid(ownerUid)
		if not oUid or not storyId then return false, "Invalid story." end
		if oUid ~= Z100.MyUid and not Util.IsAdmin() then
			return false, "Unauthorized: Only story owner or Admin can delete."
		end
		local ok, errMsg = DB.Delete(Nodes.Stories .. "/" .. oUid .. "/" .. storyId)
		if ok then
			DB.DeleteAsync(Nodes.StoryViews .. "/" .. storyId)
			if State.StoriesByUid[oUid] then
				for idx, st in ipairs(State.StoriesByUid[oUid]) do
					if st.id == storyId then table.remove(State.StoriesByUid[oUid], idx); break end
				end
			end
		end
		return ok, ok and "Story deleted." or errMsg
	end

	function Z100.Backend.ReportStory(storyObj, reason)
		if type(storyObj) ~= "table" or not storyObj.id then return false, "Invalid story." end
		local rId = "SREP_" .. tostring(Util.Now()) .. "_" .. tostring(math.random(1000, 9999))
		return DB.Put(Nodes.StoryReports .. "/" .. rId, {
			id = rId,
			storyId = storyObj.id,
			ownerUid = tostring(storyObj.ownerUid),
			ownerName = tostring(storyObj.ownerName or "Unknown"),
			caption = tostring(storyObj.caption or ""),
			reporterUid = Z100.MyUid,
			reporterName = Z100.MyName,
			reason = tostring(reason or "Inappropriate content"):sub(1, 200),
			timestamp = Util.Now(),
		})
	end

	function Z100.Backend.AdminFetchReportedStories()
		if not Util.IsAdmin() then return {} end
		local raw = DB.Get(Nodes.StoryReports)
		local list = {}
		if type(raw) == "table" then
			for id, rep in pairs(raw) do
				if type(rep) == "table" and rep.storyId then
					rep.id = rep.id or id
					table.insert(list, rep)
				end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.timestamp) or 0) > (tonumber(b.timestamp) or 0) end)
		return list
	end

	function Z100.Backend.AdminResolveStoryReport(reportObj, deleteStoryBool)
		if not Util.IsAdmin() then return false, "Admin only." end
		if deleteStoryBool and reportObj.ownerUid and reportObj.storyId then
			Z100.Backend.DeleteStory(reportObj.ownerUid, reportObj.storyId)
			Z100.Backend.AdminLogAction("delete_reported_story", reportObj.ownerUid, tostring(reportObj.storyId))
		end
		if reportObj.id then
			DB.Delete(Nodes.StoryReports .. "/" .. reportObj.id)
		end
		return true, deleteStoryBool and "Story removed & report closed." or "Report dismissed."
	end

	-- ===================================================================== --
	-- [SECTION B : YOUTUBE INNERTUBE JSON + 3-BACKUP MUSIC ENGINE (ALL DEVICES)]
	-- ===================================================================== --
	Z100.Music.ActiveSound = nil
	Z100.Music.ActiveTrack = nil
	Z100.Music.PlaySession = 0

	local function parseDurationSeconds(rawDur)
		if type(rawDur) == "number" then return math.floor(rawDur) end
		local s = tostring(rawDur or "")
		local m, sec = s:match("(%d+):(%d+)")
		if m and sec then
			return (tonumber(m) or 0) * 60 + (tonumber(sec) or 0)
		end
		return tonumber(s) or 0
	end

	function Z100.Music.ExtractVideoId(inputStr)
		local s = tostring(inputStr or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if s == "" then return nil end
		if s:match("^[%w_%-]+$") and #s == 11 then return s end
		local v1 = s:match("[?&]v=([%w_%-]+)")
		if v1 and #v1 == 11 then return v1 end
		local v2 = s:match("youtu%.be/([%w_%-]+)")
		if v2 and #v2 == 11 then return v2 end
		local v3 = s:match("youtube%.com/shorts/([%w_%-]+)")
		if v3 and #v3 == 11 then return v3 end
		return nil
	end

	-- Works on BlueStacks, Android, iOS, Tablet & PC with ZERO HTML consent-page failures!
	function Z100.Music.SearchOnline(query)
		local cleanQ = tostring(query or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if cleanQ == "" then
			return false, {}, "Enter a song name or artist to search online."
		end

		if not Util.IsAdmin() and (os.clock() - State.LastMusicSearchClock < Z100.Config.Limits.SearchCooldown) then
			task.wait(0.25)
		end
		State.LastMusicSearchClock = os.clock()

		local apiKey = Z100.Config.MusicAPI.RapidAPIKey
		local encodedQ = Util.URLEncode(cleanQ)
		local results = {}
		local seenIds = {}

		local function addResult(vid, title, artist, dur, thumb, mp3)
			vid = tostring(vid or ""):gsub("[^%w_%-]", "")
			if #vid ~= 11 or seenIds[vid] then return end
			seenIds[vid] = true
			table.insert(results, {
				videoId = vid,
				title = tostring(title or "Untitled Song"):gsub("\\u0026", "&"):gsub('\\"', '"'):sub(1, 68),
				artist = tostring(artist or "YouTube"):gsub("\\u0026", "&"):gsub('\\"', '"'):sub(1, 44),
				duration = parseDurationSeconds(dur or 0),
				thumbnail = (type(thumb) == "string" and thumb ~= "") and thumb or ("https://i.ytimg.com/vi/" .. vid .. "/hqdefault.jpg"),
				mp3Url = tostring(mp3 or ""),
			})
		end

		-- ENGINE 1 (PRIMARY): YouTube Innertube JSON API (Bypasses BlueStacks/Mobile HTML blocks!)
		local innertubeBody = {
			context = {
				client = {
					clientName = "WEB",
					clientVersion = "2.20240726.00.00",
					hl = "en",
					gl = "IN",
				},
			},
			query = cleanQ,
		}
		local itRes = DB.RawRequest("https://www.youtube.com/youtubei/v1/search?prettyPrint=false", "POST", innertubeBody, {
			["Content-Type"] = "application/json",
			["User-Agent"] = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36",
			["Origin"] = "https://www.youtube.com",
			["Referer"] = "https://www.youtube.com/",
		}, 14)

		if itRes.StatusCode == 200 and #itRes.Body > 500 then
			local okIt, itJson = pcall(function() return HttpService:JSONDecode(itRes.Body) end)
			if okIt and type(itJson) == "table" then
				local function scanNode(node)
					if type(node) ~= "table" or #results >= Z100.Config.MusicAPI.MaxResults then return end
					if node.videoRenderer and type(node.videoRenderer) == "table" then
						local vr = node.videoRenderer
						local vid = vr.videoId
						local title = (vr.title and vr.title.runs and vr.title.runs[1] and vr.title.runs[1].text)
							or (vr.title and vr.title.simpleText)
						local artist = (vr.ownerText and vr.ownerText.runs and vr.ownerText.runs[1] and vr.ownerText.runs[1].text)
							or (vr.longBylineText and vr.longBylineText.runs and vr.longBylineText.runs[1] and vr.longBylineText.runs[1].text)
						local dur = vr.lengthText and vr.lengthText.simpleText
						if vid and title then
							addResult(vid, title, artist, dur, "https://i.ytimg.com/vi/" .. tostring(vid) .. "/hqdefault.jpg", "")
						end
						return
					end
					for _, v in pairs(node) do
						if type(v) == "table" then
							scanNode(v)
							if #results >= Z100.Config.MusicAPI.MaxResults then return end
						end
					end
				end
				scanNode(itJson)
			end
		end

		-- ENGINE 2 (BACKUP 1): RapidAPI yt-search-and-download-mp3
		if #results == 0 then
			local altUrl = "https://" .. Z100.Config.MusicAPI.AltMp3Host .. "/search?q=" .. encodedQ
			local res2 = DB.RawRequest(altUrl, "GET", nil, {
				["x-rapidapi-key"] = apiKey,
				["x-rapidapi-host"] = Z100.Config.MusicAPI.AltMp3Host,
			}, 16)
			if res2.StatusCode == 200 and res2.Body ~= "" then
				local ok2, data2 = pcall(function() return HttpService:JSONDecode(res2.Body) end)
				if ok2 and type(data2) == "table" then
					local items = data2.items or data2.results or data2.videos or data2.data or data2
					if type(items) == "table" then
						for _, v in ipairs(items) do
							if type(v) == "table" then
								addResult(
									v.videoId or v.id,
									v.title,
									v.author or v.channel or v.artist,
									v.duration,
									v.thumbnail,
									v.link or v.downloadUrl or v.download_url
								)
								if #results >= Z100.Config.MusicAPI.MaxResults then break end
							end
						end
					end
				end
			end
		end

		-- ENGINE 3 (BACKUP 2): RapidAPI youtube-search-and-download
		if #results == 0 then
			local sUrl = "https://" .. Z100.Config.MusicAPI.SearchHost .. "/search?query=" .. encodedQ .. "&type=v"
			local res3 = DB.RawRequest(sUrl, "GET", nil, {
				["x-rapidapi-key"] = apiKey,
				["x-rapidapi-host"] = Z100.Config.MusicAPI.SearchHost,
			}, 16)
			if res3.StatusCode == 200 and res3.Body ~= "" then
				local ok3, data3 = pcall(function() return HttpService:JSONDecode(res3.Body) end)
				if ok3 and type(data3) == "table" and type(data3.contents) == "table" then
					for _, entry in ipairs(data3.contents) do
						local v = type(entry) == "table" and entry.video or nil
						if type(v) == "table" and v.videoId then
							local thumb = (type(v.thumbnails) == "table" and v.thumbnails[1] and v.thumbnails[1].url) or ""
							addResult(v.videoId, v.title, v.channelName, v.lengthText, thumb, "")
							if #results >= Z100.Config.MusicAPI.MaxResults then break end
						end
					end
				end
			end
		end

		-- ENGINE 4 (BACKUP 3): Direct YouTube HTML Fallback
		if #results == 0 then
			local ytRes = DB.RawRequest("https://www.youtube.com/results?search_query=" .. encodedQ, "GET", nil, {
				["User-Agent"] = "Mozilla/5.0 (Windows NT 10.0; Win64; x64) AppleWebKit/537.36",
				["Accept-Language"] = "en-US,en;q=0.9",
			}, 14)
			if ytRes.StatusCode == 200 and #ytRes.Body > 1000 then
				for vid, chunk in ytRes.Body:gmatch('"videoRenderer":%{"videoId":"([%w_%-]+)"(.-)"trackingParams"') do
					local title = chunk:match('"title":%{"runs":%[%{"text":"(.-)"%}')
					local artist = chunk:match('"ownerText":%{"runs":%[%{"text":"(.-)"') or chunk:match('"longBylineText":%{"runs":%[%{"text":"(.-)"')
					local dur = chunk:match('"lengthText":%{"simpleText":"(.-)"')
					if title then
						addResult(vid, title, artist, dur, "https://i.ytimg.com/vi/" .. vid .. "/hqdefault.jpg", "")
						if #results >= Z100.Config.MusicAPI.MaxResults then break end
					end
				end
			end
		end

		if #results == 0 then
			return false, {}, "No online songs found. Try another song title or paste a YouTube link."
		end

		State.MusicSearchResults = results
		return true, results, nil
	end

	function Z100.Music.ResolveMP3Link(videoId)
		local vid = tostring(videoId or ""):gsub("[^%w_%-]", "")
		if vid == "" then
			return false, nil, "Missing YouTube videoId."
		end

		local apiKey = Z100.Config.MusicAPI.RapidAPIKey
		local ytWatch = Util.URLEncode("https://www.youtube.com/watch?v=" .. vid)

		local endpoints = {
			{ url = "https://" .. Z100.Config.MusicAPI.AltMp3Host .. "/mp3?url=" .. ytWatch, host = Z100.Config.MusicAPI.AltMp3Host },
			{ url = "https://" .. Z100.Config.MusicAPI.AltMp3Host .. "/mp3?id=" .. vid, host = Z100.Config.MusicAPI.AltMp3Host },
			{ url = "https://" .. Z100.Config.MusicAPI.Mp3Host .. "/dl?id=" .. vid, host = Z100.Config.MusicAPI.Mp3Host },
		}

		local lastCode = 0
		for _, ep in ipairs(endpoints) do
			local res = DB.RawRequest(ep.url, "GET", nil, {
				["x-rapidapi-key"] = apiKey,
				["x-rapidapi-host"] = ep.host,
			}, 18)
			lastCode = res.StatusCode

			if res.StatusCode == 200 and res.Body ~= "" then
				local ok, d = pcall(function() return HttpService:JSONDecode(res.Body) end)
				if ok and type(d) == "table" then
					local link = tostring(d.link or d.downloadUrl or d.download_url or d.url or "")
					if link:match("^https?://") then
						return true, {
							link = link,
							title = tostring(d.title or ""),
							duration = tonumber(d.duration) or 0,
							filesize = tonumber(d.filesize) or 0,
						}, nil
					end
				end
			end
		end

		return false, nil, "Could not resolve MP3 stream (HTTP " .. tostring(lastCode) .. ")."
	end

	function Z100.Music.PrefetchTrack(trackObj)
		if type(trackObj) ~= "table" or tostring(trackObj.videoId or "") == "" then return false end
		local vid = tostring(trackObj.videoId)
		if Util.GetCachedAudioAsset(vid) then return true end
		local mp3Link = tostring(trackObj.mp3Url or "")
		if not mp3Link:match("^https?://") then
			local okRes, meta = Z100.Music.ResolveMP3Link(vid)
			if not okRes or not meta or not meta.link then return false end
			mp3Link = meta.link
			trackObj.mp3Url = mp3Link
		end
		local okAsset = Util.DownloadAudioToAsset(mp3Link, vid)
		return okAsset == true
	end

	function Z100.Music.StopAudio(soundName)
		Z100.Music.PlaySession = Z100.Music.PlaySession + 1
		if (not soundName or soundName == "ZaynV100_BroadcastMusicAudio") and State.BroadcastDriftId then
			Z100.Anim.Unregister(State.BroadcastDriftId)
			State.BroadcastDriftId = nil
		end
		local targets = soundName and { soundName } or {
			"ZaynV100_MusicAudio",
			"ZaynV100_StoryAudio",
			"ZaynV100_BroadcastMusicAudio",
		}
		for _, sName in ipairs(targets) do
			pcall(function()
				if SoundService then
					local existing = SoundService:FindFirstChild(sName)
					if existing then
						existing:Stop()
						existing:Destroy()
					end
				end
			end)
		end
		if not soundName or soundName == "ZaynV100_MusicAudio" then
			Z100.Music.ActiveSound = nil
			Z100.Music.ActiveTrack = nil
		end
	end

	local function computeSyncedPosition(playAtTs, startTime, timeLength)
		local nowP = Util.NowPrecise()
		local elapsed = math.max(0, nowP - playAtTs)
		local pos = startTime + elapsed
		if timeLength and timeLength > 1 then
			pos = pos % timeLength
		end
		return pos
	end

	local function spawnAndPlaySound(assetUrl, sName, trackObj, mySession, onStateChange)
		if not SoundService then
			if type(onStateChange) == "function" then onStateChange("error", "SoundService unavailable.") end
			return
		end

		local snd = Instance.new("Sound")
		snd.Name = sName
		snd.SoundId = assetUrl
		local baseVol = tonumber(trackObj.volume) or tonumber(State.Prefs.MusicVolume) or 0.7
		snd.Volume = math.clamp(baseVol, 0, 1)
		snd.Looped = (trackObj.looped ~= false)
		snd.Parent = SoundService

		if sName == "ZaynV100_MusicAudio" then
			Z100.Music.ActiveSound = snd
			Z100.Music.ActiveTrack = trackObj
		end

		local t0 = os.clock()
		while snd and snd.Parent and Z100.Music.PlaySession == mySession and os.clock() - t0 < 3.0 do
			if snd.IsLoaded or snd.TimeLength > 0 then break end
			task.wait(0.04)
		end
		if Z100.Music.PlaySession ~= mySession or not snd or not snd.Parent then return end

		-- EXACT-SECOND SYNCHRONIZED PLAYBACK (Uses workspace:GetServerTimeNow())
		local playAtTs = tonumber(trackObj.playAt) or 0
		local baseStart = math.max(0, tonumber(trackObj.startTime) or 0)
		local stPos = baseStart

		if playAtTs > 0 then
			local nowP = Util.NowPrecise()
			if playAtTs > nowP then
				local waitSec = math.min(playAtTs - nowP, 6.0)
				if type(onStateChange) == "function" then
					onStateChange("syncing", string.format("Syncing %.1fs...", waitSec))
				end
				while Util.NowPrecise() < playAtTs do
					if Z100.Music.PlaySession ~= mySession or not snd or not snd.Parent then return end
					task.wait(0.03)
				end
				stPos = computeSyncedPosition(playAtTs, baseStart, snd.TimeLength)
			else
				stPos = computeSyncedPosition(playAtTs, baseStart, snd.TimeLength)
			end
		end

		if snd.TimeLength > 0 and stPos >= snd.TimeLength then stPos = stPos % snd.TimeLength end
		pcall(function()
			snd.TimePosition = stPos
			snd:Play()
		end)

		-- LIVE ZERO-DRIFT LOCK FOR SAME-SERVER BROADCAST MUSIC
		if sName == "ZaynV100_BroadcastMusicAudio" and playAtTs > 0 then
			if State.BroadcastDriftId then
				Z100.Anim.Unregister(State.BroadcastDriftId)
				State.BroadcastDriftId = nil
			end
			local threshold = tonumber(Z100.Config.Limits.BroadcastDriftThreshold) or 0.35
			local lastCheck = 0
			State.BroadcastDriftId = Z100.Anim.Register(snd, function(nowClk)
				if nowClk - lastCheck < 0.75 then return end
				lastCheck = nowClk
				if not snd or not snd.Parent or not snd.IsPlaying then return end
				local tl = snd.TimeLength
				if tl <= 1 then return end
				local expected = computeSyncedPosition(playAtTs, baseStart, tl)
				local diff = math.abs(snd.TimePosition - expected)
				if diff > threshold and diff < (tl - 1.0) then
					pcall(function() snd.TimePosition = expected end)
				end
			end, false)
		end

		if type(onStateChange) == "function" then
			onStateChange("playing", snd.TimeLength > 0 and snd.TimeLength or (tonumber(trackObj.duration) or 0))
		end
	end

	function Z100.Music.PlayOnlineTrack(trackObj, soundName, onStateChange)
		local sName = soundName or "ZaynV100_MusicAudio"
		if sName == "ZaynV100_BroadcastMusicAudio" then
			Z100.Music.StopAudio("ZaynV100_BroadcastMusicAudio")
		else
			Z100.Music.StopAudio("ZaynV100_MusicAudio")
			Z100.Music.StopAudio("ZaynV100_StoryAudio")
		end

		if State.Prefs.MuteAllAudio then
			if type(onStateChange) == "function" then
				onStateChange("muted", "Audio is muted in Settings.")
			end
			return
		end

		if type(trackObj) ~= "table" or tostring(trackObj.videoId or "") == "" then
			if type(onStateChange) == "function" then
				onStateChange("error", "Invalid online track.")
			end
			return
		end

		local mySession = Z100.Music.PlaySession

		-- INSTANT FAST-PATH: If already cached locally, start playing/syncing immediately!
		local instantAsset = Util.GetCachedAudioAsset(trackObj.videoId)
		if instantAsset then
			task.spawn(function()
				spawnAndPlaySound(instantAsset, sName, trackObj, mySession, onStateChange)
			end)
			return
		end

		if type(onStateChange) == "function" then
			onStateChange("loading", "Fetching MP3...")
		end

		task.spawn(function()
			local mp3Link = tostring(trackObj.mp3Url or "")
			if not mp3Link:match("^https?://") then
				local okRes, meta, errRes = Z100.Music.ResolveMP3Link(trackObj.videoId)
				if Z100.Music.PlaySession ~= mySession then return end
				if not okRes or not meta then
					if type(onStateChange) == "function" then
						onStateChange("error", tostring(errRes or "MP3 link unavailable"))
					end
					return
				end
				mp3Link = meta.link
				trackObj.mp3Url = mp3Link
				if meta.duration and meta.duration > 0 then
					trackObj.duration = meta.duration
				end
			end

			if type(onStateChange) == "function" then
				onStateChange("loading", "Caching MP3...")
			end

			local okAsset, assetUrl, errAsset = Util.DownloadAudioToAsset(mp3Link, trackObj.videoId)
			if Z100.Music.PlaySession ~= mySession then return end

			if not okAsset then
				local okRes2, meta2 = Z100.Music.ResolveMP3Link(trackObj.videoId)
				if Z100.Music.PlaySession ~= mySession then return end
				if okRes2 and meta2 and meta2.link then
					trackObj.mp3Url = meta2.link
					okAsset, assetUrl, errAsset = Util.DownloadAudioToAsset(meta2.link, trackObj.videoId)
				end
			end

			if Z100.Music.PlaySession ~= mySession then return end
			if not okAsset or not assetUrl then
				if type(onStateChange) == "function" then
					onStateChange("error", tostring(errAsset or "Audio cache failed"))
				end
				return
			end

			spawnAndPlaySound(assetUrl, sName, trackObj, mySession, onStateChange)
		end)
	end

	-- Cloud "My Music Library" (100% FREE for all users!)
	function Z100.Backend.FetchMyMusicLibrary(forceRefresh)
		if not forceRefresh and #State.MusicLibrary > 0 then
			return State.MusicLibrary
		end
		local raw = DB.Get(Nodes.MusicLib .. "/" .. Z100.MyUid)
		local list = {}
		if type(raw) == "table" then
			for tId, tr in pairs(raw) do
				if type(tr) == "table" and tr.videoId then
					tr.id = tr.id or tId
					table.insert(list, tr)
				end
			end
		end
		table.sort(list, function(a, b) return (tonumber(a.savedAt) or 0) > (tonumber(b.savedAt) or 0) end)
		State.MusicLibrary = list
		return list
	end

	function Z100.Backend.SaveTrackToLibrary(trackObj, startTime, volume)
		if type(trackObj) ~= "table" or tostring(trackObj.videoId or "") == "" then
			return false, "Invalid song selection."
		end

		local tId = "TRK_" .. tostring(Util.Now()) .. "_" .. tostring(math.random(100, 999))
		local record = {
			id = tId,
			videoId = tostring(trackObj.videoId),
			title = tostring(trackObj.title or "Online Song"):sub(1, 68),
			artist = tostring(trackObj.artist or "YouTube"):sub(1, 44),
			duration = tonumber(trackObj.duration) or 0,
			thumbnail = tostring(trackObj.thumbnail or ""):sub(1, 220),
			startTime = math.max(0, tonumber(startTime) or tonumber(trackObj.startTime) or 0),
			volume = math.clamp(tonumber(volume) or tonumber(trackObj.volume) or 0.7, 0, 1),
			savedAt = Util.Now(),
		}

		local ok, err = DB.Put(Nodes.MusicLib .. "/" .. Z100.MyUid .. "/" .. tId, record)
		if not ok then return false, err end

		table.insert(State.MusicLibrary, 1, record)
		return true, record
	end

	function Z100.Backend.RemoveTrackFromLibrary(trackId)
		if not trackId then return false, "Invalid track." end
		local ok, err = DB.Delete(Nodes.MusicLib .. "/" .. Z100.MyUid .. "/" .. tostring(trackId))
		if ok then
			for idx, tr in ipairs(State.MusicLibrary) do
				if tr.id == trackId then table.remove(State.MusicLibrary, idx); break end
			end
		end
		return ok, ok and "Removed from My Music." or err
	end

	-- ===================================================================== --
	-- [SECTION C : SAME-SERVER-ONLY ZERO-DRIFT BROADCAST MUSIC ENGINE]
	-- ===================================================================== --
	function Z100.BroadcastMusic.GetServerNode()
		return Nodes.BroadcastMusic .. "/" .. tostring(State.JobId)
	end

	function Z100.BroadcastMusic.StopLocal()
		State.BroadcastSyncSeq = (State.BroadcastSyncSeq or 0) + 1
		Z100.Music.StopAudio("ZaynV100_BroadcastMusicAudio")
		State.ActiveBroadcastMusic = nil
		if Z100.UI.HideBroadcastMusicBar then
			Z100.UI.HideBroadcastMusicBar()
		end
	end

	function Z100.BroadcastMusic.PlayIncoming(bcData)
		if type(bcData) ~= "table" or bcData.active ~= true then
			Z100.BroadcastMusic.StopLocal()
			return
		end

		-- Strictly ignore broadcasts from other servers!
		if bcData.jobId and tostring(bcData.jobId) ~= tostring(State.JobId) then
			return
		end

		local bcId = tostring(bcData.id or "")
		local startedAt = tonumber(bcData.startedAt) or 0
		if bcId == "" or (Util.Now() - startedAt > Z100.Config.Limits.BroadcastMusicTTL) then
			Z100.BroadcastMusic.StopLocal()
			return
		end

		if State.LastBroadcastMusicId == bcId then
			return
		end

		State.LastBroadcastMusicId = bcId
		State.ActiveBroadcastMusic = bcData
		State.BroadcastMusicMutedLocally = false

		if State.Prefs.MuteAllAudio or not State.Prefs.BroadcastMusicEnabled then
			if Z100.UI.ShowBroadcastMusicBar then
				Z100.UI.ShowBroadcastMusicBar(bcData, "Muted")
			end
			return
		end

		if Z100.UI.ShowBroadcastMusicBar then
			Z100.UI.ShowBroadcastMusicBar(bcData, "Syncing...")
		end

		local trackObj = {
			videoId = tostring(bcData.videoId or ""),
			mp3Url = tostring(bcData.mp3Url or ""),
			title = tostring(bcData.title or "Server Broadcast Music"),
			artist = tostring(bcData.artist or ("@" .. tostring(bcData.by or "DJ"))),
			volume = math.clamp(tonumber(bcData.volume) or tonumber(State.Prefs.MusicVolume) or 0.7, 0, 1),
			startTime = math.max(0, tonumber(bcData.startTime) or 0),
			playAt = tonumber(bcData.playAt) or startedAt,
			looped = true,
		}

		Z100.Music.PlayOnlineTrack(trackObj, "ZaynV100_BroadcastMusicAudio", function(st, detail)
			if not Z100.UI.ShowBroadcastMusicBar then return end
			if st == "syncing" then
				Z100.UI.ShowBroadcastMusicBar(bcData, tostring(detail or "Syncing..."))
			elseif st == "playing" then
				Z100.UI.ShowBroadcastMusicBar(bcData, "SERVER SYNC")
			elseif st == "error" then
				Z100.UI.ShowBroadcastMusicBar(bcData, "Err: " .. tostring(detail):sub(1, 20))
			end
		end)
	end

	-- Broadcaster (Admin OR Rs.1500 Broadcast Pass) broadcasts ONLY to current server!
	function Z100.BroadcastMusic.AdminStart(queryOrVid, volumePct)
		Z100.Backend.FetchEntitlements(Z100.MyUid, true)
		if not Z100.Backend.HasBroadcastMusicPass(Z100.MyUid) then
			return false, "Broadcast Music requires the Rs." .. tostring(Z100.Backend.GetBroadcastPassPrice()) .. " Broadcast Pass!"
		end

		local raw = tostring(queryOrVid or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if raw == "" then
			return false, "Enter a song name, YouTube URL, or 11-char videoId."
		end

		local vid = Z100.Music.ExtractVideoId(raw)
		local title = "Server Broadcast Track"
		local artist = "ZAYN Server Radio"
		local mp3Url = ""

		if not vid then
			local okS, tracks, errS = Z100.Music.SearchOnline(raw)
			if not okS or #tracks == 0 then
				return false, tostring(errS or "Could not find song on YouTube.")
			end
			vid = tracks[1].videoId
			title = tracks[1].title
			artist = tracks[1].artist
			mp3Url = tostring(tracks[1].mp3Url or "")
		end

		-- Step 1: Resolve direct MP3 URL ONCE on broadcaster (ZERO RapidAPI calls for listeners!)
		if not mp3Url:match("^https?://") then
			local okRes, meta, errRes = Z100.Music.ResolveMP3Link(vid)
			if not okRes or not meta or not meta.link then
				return false, tostring(errRes or "Could not resolve MP3 stream.")
			end
			mp3Url = meta.link
			if (title == "Server Broadcast Track") and meta.title and meta.title ~= "" then
				title = meta.title
			end
		end

		-- Step 2: Pre-cache locally on broadcaster first
		Util.DownloadAudioToAsset(mp3Url, vid)

		-- Step 3: Schedule synchronized drop using exact server clock (workspace:GetServerTimeNow())
		local nowP = Util.NowPrecise()
		local leadSec = tonumber(Z100.Config.Limits.BroadcastSyncLeadSec) or 3.0
		local playAtTs = nowP + leadSec

		local payload = {
			id = "BCM_" .. tostring(math.floor(nowP)) .. "_" .. tostring(math.random(100, 999)),
			active = true,
			jobId = tostring(State.JobId),
			videoId = vid,
			mp3Url = mp3Url,
			title = tostring(title):sub(1, 60),
			artist = tostring(artist):sub(1, 40),
			volume = math.clamp((tonumber(volumePct) or 70) / 100, 0.1, 1.0),
			startTime = 0,
			playAt = playAtTs,
			by = Z100.MyName,
			startedAt = math.floor(nowP),
		}

		local ok, err = DB.Put(Z100.BroadcastMusic.GetServerNode(), payload)
		if not ok then
			return false, tostring(err or "Failed to publish Server Broadcast Music.")
		end

		if Util.IsAdmin() then
			Z100.Backend.AdminLogAction("broadcast_music_start", "", payload.title .. " (" .. vid .. ") [Server]")
		end

		Z100.BroadcastMusic.PlayIncoming(payload)
		return true, "Server Radio LIVE (Same Server Only): " .. payload.title
	end

	function Z100.BroadcastMusic.AdminStop()
		Z100.Backend.FetchEntitlements(Z100.MyUid, true)
		if not Z100.Backend.HasBroadcastMusicPass(Z100.MyUid) then
			return false, "Broadcast Music requires the Rs." .. tostring(Z100.Backend.GetBroadcastPassPrice()) .. " Broadcast Pass!"
		end
		local ok, err = DB.Put(Z100.BroadcastMusic.GetServerNode(), {
			id = "STOP_" .. tostring(Util.Now()),
			active = false,
			jobId = tostring(State.JobId),
			by = Z100.MyName,
			stoppedAt = Util.Now(),
		})
		if ok then
			if Util.IsAdmin() then
				Z100.Backend.AdminLogAction("broadcast_music_stop", "", "Stopped server broadcast music")
			end
			Z100.BroadcastMusic.StopLocal()
			return true, "Server Broadcast Music stopped."
		end
		return false, tostring(err or "Failed to stop Broadcast Music.")
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 7 / 15 : 400x380 SHELL, ZERO CORNER BLEED, LOCKED DRAG & HOME BAR
-- ========================================================================= --

do
	local UserInputService = Z100.Services.UIS
	local Lighting = Z100.Services.Lighting
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util

	Z100.UI.HomeBarBtn = nil
	Z100.UI.HomeBarBadge = nil

	-- ===================================================================== --
	-- [SECTION A : BADGE UPDATER, INBOX RED DOT SYNC & ACTIVE HOME BAR]
	-- ===================================================================== --
	function Z100.UI.UpdateBadges()
		local notifCount = (State.UnreadNotifs or 0) + Util.CountKeys(State.Requests)
		local dmUnread = 0
		if Z100.Chat.GetTotalUnreadDMs then
			dmUnread = Z100.Chat.GetTotalUnreadDMs()
		end
		local total = notifCount + dmUnread

		if Z100.UI.HomeBarBadge and Z100.UI.HomeBarBadge.Parent then
			if total > 0 then
				Z100.UI.HomeBarBadge.Visible = true
				Z100.UI.HomeBarBadge.Text = total > 9 and "9+" or tostring(total)
			else
				Z100.UI.HomeBarBadge.Visible = false
			end
		end

		if Z100.Chat.UpdateInboxRedDot then
			pcall(Z100.Chat.UpdateInboxRedDot, dmUnread)
		end
	end

	function Z100.UI.UpdateNavActive(screenId)
		local p = Z100.Theme.Get()
		local activeId = screenId or State.ActiveScreen or "Home"
		local btn = Z100.UI.HomeBarBtn
		if btn and btn.Parent then
			local isHome = (activeId == "Home")
			btn.TextColor3 = isHome and p.Accent or p.TextPrimary
			btn.Text = isHome and "HOME" or "<  BACK TO HOME"
		end
	end

	-- ===================================================================== --
	-- [SECTION B : LIVE 7-THEME SHELL SYNC (INCLUDING PEARL WHITE)]
	-- ===================================================================== --
	function Z100.UI.ApplyDesignTheme()
		local p = Z100.Theme.Get()

		if Z100.UI.MainFrame then
			Z100.UI.MainFrame.BackgroundColor3 = p.BgRoot
		end
		if Z100.UI.MainGrad then
			Z100.UI.MainGrad.Color = ColorSequence.new(p.BgGradA, p.BgGradB)
		end
		if Z100.UI.MainStroke then
			Z100.UI.MainStroke.Color = p.BorderGlow
		end
		if Z100.UI.Header then
			Z100.UI.Header.BackgroundColor3 = p.Surface
		end
		if Z100.UI.HeaderMask then
			Z100.UI.HeaderMask.BackgroundColor3 = p.Surface
		end
		if Z100.UI.HeaderTitle then
			Z100.UI.HeaderTitle.TextColor3 = p.TextPrimary
		end
		if Z100.UI.HeaderSub then
			Z100.UI.HeaderSub.TextColor3 = p.TextSecondary
		end
		if Z100.UI.BackBtn then
			Z100.UI.BackBtn.TextColor3 = p.Accent
		end
		if Z100.UI.CloseBtn then
			Z100.UI.CloseBtn.TextColor3 = p.TextSecondary
		end
		if Z100.UI.BottomNav then
			Z100.UI.BottomNav.BackgroundColor3 = p.Surface
		end
		if Z100.UI.BottomMask then
			Z100.UI.BottomMask.BackgroundColor3 = p.Surface
		end
		if Z100.UI.ToggleStroke then
			Z100.UI.ToggleStroke.Color = p.BorderGlow
		end

		Z100.UI.UpdateNavActive(State.ActiveScreen)
	end

	-- ===================================================================== --
	-- [SECTION C : LIVE SAME-SERVER BROADCAST MUSIC MINI-BAR]
	-- ===================================================================== --
	local function updateContentHostBounds()
		local host = Z100.UI.ContentHost
		if not host or not host.Parent then return end
		local HEADER_H = Z100.Config.Window.HeaderHeight or 38
		local BOTTOM_H = Z100.Config.Window.BottomNavHeight or 38
		local bcH = (Z100.UI.BroadcastMusicBar and Z100.UI.BroadcastMusicBar.Visible) and 28 or 0
		host.Position = UDim2.new(0, 0, 0, HEADER_H + bcH)
		host.Size = UDim2.new(1, 0, 1, -(HEADER_H + BOTTOM_H + bcH))
	end

	function Z100.UI.ShowBroadcastMusicBar(bcData, statusText)
		local bar = Z100.UI.BroadcastMusicBar
		local lbl = Z100.UI.BroadcastMusicLbl
		if not bar or not bar.Parent or not lbl then return end
		local title = type(bcData) == "table" and tostring(bcData.title or "Server Radio") or "Server Radio"
		local st = tostring(statusText or "LIVE")
		lbl.Text = "RADIO: " .. title:sub(1, 24) .. " | " .. st
		bar.Visible = true
		updateContentHostBounds()
	end

	function Z100.UI.HideBroadcastMusicBar()
		local bar = Z100.UI.BroadcastMusicBar
		if bar and bar.Parent then
			bar.Visible = false
			updateContentHostBounds()
		end
	end

	-- ===================================================================== --
	-- [SECTION D : BUILD 400x380 MASTER SHELL (ZERO CORNER BLEED & ZERO BOX)]
	-- ===================================================================== --
	function Z100.UI.BuildMasterShell()
		local p = Z100.Theme.Get()
		local CORNER_R = Z100.Config.Window.CornerRadius or 12
		local HEADER_H = Z100.Config.Window.HeaderHeight or 38
		local BOTTOM_H = Z100.Config.Window.BottomNavHeight or 38

		-- 1. Root ScreenGui
		local gui = Instance.new("ScreenGui")
		gui.Name = Util.RandomGuiName()
		gui.ResetOnSpawn = false
		gui.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
		gui.IgnoreGuiInset = true

		local okParent = pcall(function() gui.Parent = Z100.Exec.GetGuiRoot() end)
		if not okParent or not gui.Parent then
			gui.Parent = Z100.Player:WaitForChild("PlayerGui", 10)
		end
		Z100.UI.ScreenGui = gui

		Util.TrackConn(gui.Destroying:Connect(function()
			if Lighting and Lighting:FindFirstChild("ZaynV100_Blur") then
				Lighting.ZaynV100_Blur:Destroy()
			end
			local env = (type(getgenv) == "function" and pcall(getgenv) and getgenv()) or _G
			if type(env) == "table" and type(env.ZaynV100_Cleanup) == "function" then
				pcall(env.ZaynV100_Cleanup)
			end
		end))

		-- 2. Toast Notification Stack
		local toastWrap = Instance.new("Frame", gui)
		toastWrap.Name = "ZaynV100_ToastContainer"
		toastWrap.Size = UDim2.new(0, 260, 0.58, 0)
		toastWrap.AnchorPoint = Vector2.new(1, 1)
		toastWrap.Position = UDim2.new(1, -12, 1, -12)
		toastWrap.BackgroundTransparency = 1
		toastWrap.ZIndex = 2000
		local tLay = Instance.new("UIListLayout", toastWrap)
		tLay.Padding = UDim.new(0, 6)
		tLay.VerticalAlignment = Enum.VerticalAlignment.Bottom
		tLay.HorizontalAlignment = Enum.HorizontalAlignment.Right
		tLay.SortOrder = Enum.SortOrder.LayoutOrder
		Z100.UI.ToastContainer = toastWrap

		-- 3. Floating Draggable Toggle Button
		local toggleBtn = Instance.new("ImageButton", gui)
		toggleBtn.Name = "ZaynV100_ToggleBtn"
		toggleBtn.Size = UDim2.new(0, 44, 0, 44)
		toggleBtn.Position = UDim2.new(0, 14, 0.44, -22)
		toggleBtn.BackgroundColor3 = p.Surface
		toggleBtn.Image = "rbxthumb://type=Asset&id=88879794421294&w=150&h=150"
		toggleBtn.ScaleType = Enum.ScaleType.Crop
		toggleBtn.Active = true
		toggleBtn.Draggable = true
		toggleBtn.ZIndex = 1800
		C.Corner(toggleBtn, Z100.Theme.Tokens.Radius.Pill)
		local tSt = C.Stroke(toggleBtn, p.BorderGlow, 1.8, 0)
		Z100.UI.ToggleBtn = toggleBtn
		Z100.UI.ToggleStroke = tSt

		-- 4. Main Window (Exact 400 x 380, Clean Rounded Outer Border)
		local _, winW, winH = Z100.UI.ComputeWindowBounds()

		local main = Instance.new("Frame", gui)
		main.Name = "ZaynV100_MainWindow"
		main.Size = UDim2.new(0, winW, 0, winH)
		main.AnchorPoint = Vector2.new(0.5, 0.5)
		main.Position = UDim2.new(0.5, 0, 0.5, 0)
		main.BackgroundColor3 = p.BgRoot
		main.BorderSizePixel = 0
		main.ClipsDescendants = true
		main.Visible = true
		main.Active = true
		main.ZIndex = 10
		C.Corner(main, UDim.new(0, CORNER_R))

		local mGrad = Instance.new("UIGradient", main)
		mGrad.Rotation = 135
		mGrad.Color = ColorSequence.new(p.BgGradA, p.BgGradB)
		local mStroke = C.Stroke(main, p.BorderGlow, 1.5, 0.15)

		Z100.UI.MainFrame = main
		Z100.UI.MainGrad = mGrad
		Z100.UI.MainStroke = mStroke

		toggleBtn.MouseButton1Click:Connect(function()
			main.Visible = not main.Visible
		end)

		-- 5. Dedicated Modal Overlay Layer (Matched Rounded Corners)
		local modalLayer = Instance.new("Frame", main)
		modalLayer.Name = "ZaynV100_ModalLayer"
		modalLayer.Size = UDim2.new(1, 0, 1, 0)
		modalLayer.BackgroundTransparency = 1
		modalLayer.ClipsDescendants = true
		modalLayer.ZIndex = 290
		C.Corner(modalLayer, UDim.new(0, CORNER_R))
		Z100.UI.ModalLayer = modalLayer

		-- 6. Top Header Bar (Matched Top UICorner + Bottom Mask = ZERO Corner Bleed!)
		local header = Instance.new("Frame", main)
		header.Name = "TopHeader"
		header.Size = UDim2.new(1, 0, 0, HEADER_H)
		header.BackgroundColor3 = p.Surface
		header.BorderSizePixel = 0
		header.Active = true
		header.ZIndex = 50
		C.Corner(header, UDim.new(0, CORNER_R))
		Z100.UI.Header = header

		local hMask = Instance.new("Frame", header)
		hMask.Name = "HeaderBottomMask"
		hMask.Size = UDim2.new(1, 0, 0, CORNER_R)
		hMask.Position = UDim2.new(0, 0, 1, -CORNER_R)
		hMask.BackgroundColor3 = p.Surface
		hMask.BorderSizePixel = 0
		hMask.ZIndex = 50
		Z100.UI.HeaderMask = hMask

		local hDivider = Instance.new("Frame", header)
		hDivider.Size = UDim2.new(1, 0, 0, 1)
		hDivider.Position = UDim2.new(0, 0, 1, -1)
		hDivider.BackgroundColor3 = p.Border
		hDivider.BackgroundTransparency = 0.45
		hDivider.BorderSizePixel = 0
		hDivider.ZIndex = 51

		-- Isolated Header-Only Dragging (Never shakes or scrolls Profile/Content!)
		do
			local dragging, dragInput, startPos, origPos = false, nil, nil, nil
			header.InputBegan:Connect(function(inp)
				if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
					dragging = true
					dragInput = inp
					startPos = inp.Position
					origPos = main.Position
					inp.Changed:Connect(function()
						if inp.UserInputState == Enum.UserInputState.End then
							dragging = false
							dragInput = nil
						end
					end)
				end
			end)
			Util.TrackConn(UserInputService.InputChanged:Connect(function(inp)
				if dragging and (inp == dragInput or inp.UserInputType == Enum.UserInputType.MouseMovement) then
					local d = inp.Position - startPos
					main.Position = UDim2.new(origPos.X.Scale, origPos.X.Offset + d.X, origPos.Y.Scale, origPos.Y.Offset + d.Y)
				end
			end))
		end

		-- Clean Back Arrow (100% Roblox-safe "<")
		local backBtn = Instance.new("TextButton", header)
		backBtn.Name = "BackBtn"
		backBtn.Size = UDim2.new(0, 26, 0, 26)
		backBtn.Position = UDim2.new(0, 8, 0.5, -13)
		backBtn.BackgroundTransparency = 1
		backBtn.AutoButtonColor = false
		backBtn.Font = Z100.Theme.Tokens.Fonts.Heading
		backBtn.TextSize = 15
		backBtn.TextColor3 = p.Accent
		backBtn.Text = "<"
		backBtn.Visible = false
		backBtn.ZIndex = 52
		backBtn.MouseButton1Click:Connect(function()
			if Z100.Router.GoBack then Z100.Router.GoBack() end
		end)
		Z100.UI.BackBtn = backBtn

		local titleLbl = Instance.new("TextLabel", header)
		titleLbl.Name = "HeaderTitle"
		titleLbl.Size = UDim2.new(1, -110, 0, 18)
		titleLbl.Position = UDim2.new(0, 12, 0, 4)
		titleLbl.BackgroundTransparency = 1
		titleLbl.Font = Z100.Theme.Tokens.Fonts.Heading
		titleLbl.TextSize = 12
		titleLbl.TextColor3 = p.TextPrimary
		titleLbl.TextXAlignment = Enum.TextXAlignment.Left
		titleLbl.ClipsDescendants = true
		titleLbl.Text = "ZAYN SOCIAL V100.6"
		titleLbl.ZIndex = 52
		Z100.UI.HeaderTitle = titleLbl

		local subLbl = Instance.new("TextLabel", header)
		subLbl.Name = "HeaderSub"
		subLbl.Size = UDim2.new(1, -110, 0, 12)
		subLbl.Position = UDim2.new(0, 12, 0, 22)
		subLbl.BackgroundTransparency = 1
		subLbl.Font = Z100.Theme.Tokens.Fonts.Body
		subLbl.TextSize = 9
		subLbl.TextColor3 = p.TextSecondary
		subLbl.TextXAlignment = Enum.TextXAlignment.Left
		subLbl.ClipsDescendants = true
		subLbl.Text = "TITANGUARD OMNI-SYNC"
		subLbl.ZIndex = 52
		Z100.UI.HeaderSub = subLbl

		-- Header Right Controls (100% Roblox-Safe "ADM" and "X" — ZERO BOX!)
		local rightRow = Instance.new("Frame", header)
		rightRow.Size = UDim2.new(0, 74, 1, 0)
		rightRow.Position = UDim2.new(1, -80, 0, 0)
		rightRow.BackgroundTransparency = 1
		rightRow.ZIndex = 52
		C.ListLayout(rightRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Right, Enum.VerticalAlignment.Center)

		if Util.IsAdmin() then
			local admBtn = Instance.new("TextButton", rightRow)
			admBtn.Size = UDim2.new(0, 36, 0, 22)
			admBtn.BackgroundColor3 = Color3.fromRGB(170, 36, 56)
			admBtn.AutoButtonColor = false
			admBtn.Font = Z100.Theme.Tokens.Fonts.Heading
			admBtn.TextSize = 9
			admBtn.TextColor3 = Color3.fromRGB(255, 255, 255)
			admBtn.Text = "ADM"
			admBtn.LayoutOrder = 1
			admBtn.ZIndex = 53
			C.Corner(admBtn, Z100.Theme.Tokens.Radius.XS)
			admBtn.MouseButton1Click:Connect(function()
				if Z100.Router.Navigate then Z100.Router.Navigate("Admin") end
			end)
		end

		local minBtn = Instance.new("TextButton", rightRow)
		minBtn.Name = "CleanCloseBtn"
		minBtn.Size = UDim2.new(0, 26, 0, 26)
		minBtn.BackgroundTransparency = 1
		minBtn.AutoButtonColor = false
		minBtn.Font = Z100.Theme.Tokens.Fonts.Heading
		minBtn.TextSize = 13
		minBtn.TextColor3 = p.TextSecondary
		minBtn.Text = "X"
		minBtn.LayoutOrder = 2
		minBtn.ZIndex = 53
		minBtn.MouseButton1Click:Connect(function()
			main.Visible = false
		end)
		Z100.UI.CloseBtn = minBtn

		-- 7. Live Broadcast Music Mini-Bar
		local bcBar = Instance.new("Frame", main)
		bcBar.Name = "BroadcastMusicBar"
		bcBar.Size = UDim2.new(1, 0, 0, 28)
		bcBar.Position = UDim2.new(0, 0, 0, HEADER_H)
		bcBar.BackgroundColor3 = Color3.fromRGB(14, 30, 38)
		bcBar.BorderSizePixel = 0
		bcBar.Visible = false
		bcBar.ClipsDescendants = true
		bcBar.ZIndex = 48
		Z100.UI.BroadcastMusicBar = bcBar

		local bcLbl = Instance.new("TextLabel", bcBar)
		bcLbl.Size = UDim2.new(1, -60, 1, 0)
		bcLbl.Position = UDim2.new(0, 10, 0, 0)
		bcLbl.BackgroundTransparency = 1
		bcLbl.Font = Z100.Theme.Tokens.Fonts.Title
		bcLbl.TextSize = 9
		bcLbl.TextColor3 = Color3.fromRGB(0, 240, 195)
		bcLbl.TextXAlignment = Enum.TextXAlignment.Left
		bcLbl.ClipsDescendants = true
		bcLbl.Text = "RADIO LIVE"
		bcLbl.ZIndex = 49
		Z100.UI.BroadcastMusicLbl = bcLbl

		C.Button(bcBar, {
			Size = UDim2.new(0, 46, 0, 20),
			Position = UDim2.new(1, -54, 0.5, -10),
			Variant = "danger",
			Text = "Mute",
			TextSize = 9,
			ZIndex = 49,
			OnClick = function()
				State.BroadcastMusicMutedLocally = true
				Z100.BroadcastMusic.StopLocal()
			end,
		})

		-- 8. Clean Single HOME Bottom Bar (Matched Bottom UICorner + Top Mask = ZERO Corner Bleed!)
		local bottomNav = Instance.new("Frame", main)
		bottomNav.Name = "SingleHomeBar"
		bottomNav.Size = UDim2.new(1, 0, 0, BOTTOM_H)
		bottomNav.Position = UDim2.new(0, 0, 1, -BOTTOM_H)
		bottomNav.BackgroundColor3 = p.Surface
		bottomNav.BorderSizePixel = 0
		bottomNav.Active = true
		bottomNav.ZIndex = 45
		C.Corner(bottomNav, UDim.new(0, CORNER_R))
		Z100.UI.BottomNav = bottomNav

		local bMask = Instance.new("Frame", bottomNav)
		bMask.Name = "BottomTopMask"
		bMask.Size = UDim2.new(1, 0, 0, CORNER_R)
		bMask.Position = UDim2.new(0, 0, 0, 0)
		bMask.BackgroundColor3 = p.Surface
		bMask.BorderSizePixel = 0
		bMask.ZIndex = 45
		Z100.UI.BottomMask = bMask

		local bDiv = Instance.new("Frame", bottomNav)
		bDiv.Size = UDim2.new(1, 0, 0, 1)
		bDiv.BackgroundColor3 = p.Border
		bDiv.BackgroundTransparency = 0.45
		bDiv.BorderSizePixel = 0
		bDiv.ZIndex = 46

		local homeBtn = Instance.new("TextButton", bottomNav)
		homeBtn.Name = "HomeBarButton"
		homeBtn.Size = UDim2.new(1, 0, 1, 0)
		homeBtn.BackgroundTransparency = 1
		homeBtn.AutoButtonColor = false
		homeBtn.Font = Z100.Theme.Tokens.Fonts.Heading
		homeBtn.TextSize = 11
		homeBtn.TextColor3 = p.Accent
		homeBtn.Text = "HOME"
		homeBtn.ZIndex = 47
		homeBtn.MouseButton1Click:Connect(function()
			if Z100.Router.Navigate then
				Z100.Router.Navigate("Home")
			end
		end)
		Z100.UI.HomeBarBtn = homeBtn

		local homeBadge = Instance.new("TextLabel", bottomNav)
		homeBadge.Name = "HomeAlertBadge"
		homeBadge.Size = UDim2.new(0, 18, 0, 15)
		homeBadge.Position = UDim2.new(1, -28, 0.5, -7)
		homeBadge.BackgroundColor3 = p.Danger
		homeBadge.Font = Z100.Theme.Tokens.Fonts.Heading
		homeBadge.TextSize = 8
		homeBadge.TextColor3 = Color3.fromRGB(255, 255, 255)
		homeBadge.Text = "0"
		homeBadge.Visible = false
		homeBadge.ZIndex = 48
		C.Corner(homeBadge, Z100.Theme.Tokens.Radius.Pill)
		Z100.UI.HomeBarBadge = homeBadge

		-- 9. Primary Screen Content Host
		local contentHost = Instance.new("Frame", main)
		contentHost.Name = "ContentHost"
		contentHost.BackgroundTransparency = 1
		contentHost.ClipsDescendants = true
		contentHost.ZIndex = 20
		Z100.UI.ContentHost = contentHost
		updateContentHostBounds()

		-- 10. Responsive Window Bounds Adapter (400 x 380 locked)
		local function applyResponsiveLayout(_, w, h)
			main.Size = UDim2.new(0, w, 0, h)
			updateContentHostBounds()
		end

		Z100.UI.OnResponsiveChange(applyResponsiveLayout)
		applyResponsiveLayout("Compact", winW, winH)

		local cam = workspace.CurrentCamera
		if cam then
			Util.TrackConn(cam:GetPropertyChangedSignal("ViewportSize"):Connect(function()
				Z100.UI.NotifyResponsive()
			end))
		end

		Z100.UI.UpdateNavActive("Home")
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 8 / 15 : INSTANT 0ms HOME FEATURE HUB & SAME-SERVER BROADCAST MUSIC
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend

	local homeRenderSeq = 0

	-- ===================================================================== --
	-- [SECTION A : INSTANT 0ms HOME FEATURE HUB (ZERO BLOCKING WAIT)]
	-- ===================================================================== --
	function Z100.Screens.RenderHome(host)
		if not host or not host.Parent then return end

		homeRenderSeq = homeRenderSeq + 1
		local mySeq = homeRenderSeq
		local p = Z100.Theme.Get()

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_HomeScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 24)

		local cachedProf = State.Profiles[Z100.MyUid]
		local hasBundle = Backend.HasCosmeticsBundle(Z100.MyUid)
		local hasBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
		local bundlePrice = Backend.GetBundlePrice()
		local broadcastPrice = Backend.GetBroadcastPassPrice()
		local unreadAlerts = (State.UnreadNotifs or 0) + Util.CountKeys(State.Requests)
		local unreadDMs = Z100.Chat.GetTotalUnreadDMs and Z100.Chat.GetTotalUnreadDMs() or 0

		-- ================================================================= --
		-- 1. WELCOME HERO CARD (RENDERS INSTANTLY AT 0ms)
		-- ================================================================= --
		local hero = C.Card(scroll, {
			Name = "HomeWelcomeHero",
			LayoutOrder = 1,
			FixedHeight = true,
			Size = UDim2.new(1, 0, 0, 72),
			BackgroundColor3 = p.SurfaceElev,
			StrokeColor = p.BorderGlow,
			StrokeThickness = 1.2,
			Padding = false,
			UseList = false,
			ZIndex = 24,
		})

		local hGrad = Instance.new("UIGradient", hero)
		hGrad.Rotation = 135
		hGrad.Color = ColorSequence.new(p.SurfaceElev, p.Card)

		local avWrap = Instance.new("Frame", hero)
		avWrap.Size = UDim2.new(0, 48, 0, 48)
		avWrap.Position = UDim2.new(0, 10, 0.5, -24)
		avWrap.BackgroundColor3 = p.BgRoot
		avWrap.ZIndex = 26
		C.Corner(avWrap, Z100.Theme.Tokens.Radius.Pill)

		local avImg = Instance.new("ImageButton", avWrap)
		avImg.Size = UDim2.new(1, -4, 1, -4)
		avImg.Position = UDim2.new(0.5, 0, 0.5, 0)
		avImg.AnchorPoint = Vector2.new(0.5, 0.5)
		avImg.BackgroundTransparency = 1
		avImg.ScaleType = Enum.ScaleType.Crop
		avImg.ZIndex = 27
		C.Corner(avImg, Z100.Theme.Tokens.Radius.Pill)
		Util.LoadAvatarHeadshot(avImg, Z100.MyUid, cachedProf and cachedProf.customAvatar)
		if cachedProf and cachedProf.decoration and cachedProf.decoration ~= "none" then
			Z100.Anim.ApplyAvatarDecoration(avWrap, cachedProf.decoration, true)
		else
			C.Stroke(avWrap, p.Accent, 1.8, 0.1)
		end
		avImg.MouseButton1Click:Connect(function()
			Z100.Router.OpenProfile(Z100.MyUid)
		end)

		local wText = Instance.new("TextLabel", hero)
		wText.Size = UDim2.new(1, -148, 0, 44)
		wText.Position = UDim2.new(0, 68, 0.5, -22)
		wText.BackgroundTransparency = 1
		wText.Font = Z100.Theme.Tokens.Fonts.Body
		wText.TextSize = 11
		wText.TextColor3 = p.TextPrimary
		wText.TextXAlignment = Enum.TextXAlignment.Left
		wText.ClipsDescendants = true
		wText.RichText = true
		wText.ZIndex = 26
		local dispName = (cachedProf and cachedProf.displayName) or Z100.Player.DisplayName
		wText.Text = Util.RichFont("Welcome back,", p.TextSecondary, 9)
			.. "\n<b>" .. Util.RichFont(dispName, p.TextPrimary, 13) .. "</b>"
			.. "\n" .. Util.RichFont("@" .. Z100.MyName, p.TextMuted, 9)

		C.Button(hero, {
			Size = UDim2.new(0, 72, 0, 28),
			Position = UDim2.new(1, -80, 0.5, -14),
			Variant = "primary",
			Text = "Profile >",
			TextSize = 10,
			ZIndex = 27,
			OnClick = function() Z100.Router.OpenProfile(Z100.MyUid) end,
		})

		-- ================================================================= --
		-- 2. ALL FEATURES HUB GRID (INSTANT 0ms LAUNCHER — ZERO □ BOXES)
		-- ================================================================= --
		local hubCard = C.Card(scroll, {
			Name = "HomeFeaturesHub",
			LayoutOrder = 2,
			PadY = 8,
			PadX = 8,
			ListGap = 6,
			ZIndex = 24,
		})

		C.SectionHeader(hubCard, "Features Hub", "Tap any module to open", 1)

		local hubFeatures = {
			{
				Tag = "DM", Label = "Chat", Badge = unreadDMs, Accent = p.Accent,
				Fn = function() Z100.Router.Navigate("Messages") end,
			},
			{
				Tag = "24H", Label = "Stories", Badge = 0, Accent = Color3.fromRGB(255, 72, 152),
				Fn = function() Z100.Router.Navigate("Stories") end,
			},
			{
				Tag = "ME", Label = "Profile", Badge = 0, Accent = p.Info,
				Fn = function() Z100.Router.OpenProfile(Z100.MyUid) end,
			},
			{
				Tag = "MP3", Label = "Music", Badge = 0, Accent = Color3.fromRGB(0, 232, 185),
				Fn = function() Z100.Router.Navigate("MusicStudio") end,
			},
			{
				Tag = "LIVE", Label = "Radio", Badge = (State.ActiveBroadcastMusic and 1 or 0), Accent = Color3.fromRGB(0, 220, 255),
				Fn = function() Z100.Router.Navigate("BroadcastMusic") end,
			},
			{
				Tag = "NEW", Label = "Alerts", Badge = unreadAlerts, Accent = p.Warning,
				Fn = function() Z100.Router.Navigate("Notifications") end,
			},
			{
				Tag = "VIP", Label = "Store", Badge = 0, Accent = p.Gold,
				Fn = function() Z100.Router.OpenStore("Decorations") end,
			},
			{
				Tag = "UI", Label = "Themes", Badge = 0, Accent = p.TextSecondary,
				Fn = function() Z100.Router.Navigate("Settings") end,
			},
		}

		local gridWrap = Instance.new("Frame", hubCard)
		gridWrap.Size = UDim2.new(1, 0, 0, 108)
		gridWrap.BackgroundTransparency = 1
		gridWrap.LayoutOrder = 2
		gridWrap.ZIndex = 25

		local grid = Instance.new("UIGridLayout", gridWrap)
		grid.CellSize = UDim2.new(0.25, -5, 0, 50)
		grid.CellPadding = UDim2.new(0, 6, 0, 6)
		grid.HorizontalAlignment = Enum.HorizontalAlignment.Center
		grid.SortOrder = Enum.SortOrder.LayoutOrder

		for idx, feat in ipairs(hubFeatures) do
			local tile = Instance.new("TextButton", gridWrap)
			tile.Name = "HubTile_" .. feat.Label
			tile.BackgroundColor3 = p.SurfaceElev
			tile.AutoButtonColor = false
			tile.ClipsDescendants = true
			tile.Text = ""
			tile.LayoutOrder = idx
			tile.ZIndex = 26
			C.Corner(tile, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(tile, feat.Accent, 1.0, 0.55)
			C.AttachButtonFeedback(tile, 1.04)

			local tagPill = Instance.new("TextLabel", tile)
			tagPill.Size = UDim2.new(0, 38, 0, 18)
			tagPill.Position = UDim2.new(0.5, -19, 0, 7)
			tagPill.BackgroundColor3 = feat.Accent
			tagPill.BackgroundTransparency = 0.82
			tagPill.Font = Z100.Theme.Tokens.Fonts.Heading
			tagPill.TextSize = 9
			tagPill.TextColor3 = feat.Accent
			tagPill.Text = feat.Tag
			tagPill.ZIndex = 27
			C.Corner(tagPill, Z100.Theme.Tokens.Radius.XS)

			local lbl = Instance.new("TextLabel", tile)
			lbl.Size = UDim2.new(1, -4, 0, 14)
			lbl.Position = UDim2.new(0, 2, 1, -17)
			lbl.BackgroundTransparency = 1
			lbl.Font = Z100.Theme.Tokens.Fonts.Title
			lbl.TextSize = 9
			lbl.TextColor3 = p.TextPrimary
			lbl.ClipsDescendants = true
			lbl.Text = feat.Label
			lbl.ZIndex = 27

			if feat.Badge and feat.Badge > 0 then
				local bdg = Instance.new("TextLabel", tile)
				bdg.Size = UDim2.new(0, 16, 0, 14)
				bdg.Position = UDim2.new(1, -18, 0, 3)
				bdg.BackgroundColor3 = (feat.Label == "Radio") and p.Success or p.Danger
				bdg.Font = Z100.Theme.Tokens.Fonts.Heading
				bdg.TextSize = 8
				bdg.TextColor3 = Color3.fromRGB(255, 255, 255)
				bdg.Text = (feat.Label == "Radio") and "ON" or (feat.Badge > 9 and "9+" or tostring(feat.Badge))
				bdg.ZIndex = 28
				C.Corner(bdg, Z100.Theme.Tokens.Radius.Pill)
			end

			tile.MouseButton1Click:Connect(feat.Fn)
		end

		if Util.IsAdmin() then
			C.Button(hubCard, {
				Height = 28,
				Variant = "danger",
				Text = "OWNER ADMIN CONTROL PANEL",
				TextSize = 10,
				LayoutOrder = 3,
				ZIndex = 26,
				OnClick = function() Z100.Router.Navigate("Admin") end,
			})
		end

		-- ================================================================= --
		-- 3. HORIZONTAL STORIES CAROUSEL (SHOWS IMMEDIATELY, FILLS LIVE)
		-- ================================================================= --
		local storyCard = C.Card(scroll, {
			Name = "HomeStoriesCarousel",
			LayoutOrder = 3,
			PadY = 8,
			PadX = 10,
			ListGap = 5,
			ZIndex = 24,
		})

		C.SectionHeader(storyCard, "Stories", "24h photo & free music stories", 1, "See All >", function()
			Z100.Router.Navigate("Stories")
		end)

		local stScroll = Instance.new("ScrollingFrame", storyCard)
		stScroll.Size = UDim2.new(1, 0, 0, 68)
		stScroll.BackgroundTransparency = 1
		stScroll.ScrollBarThickness = 2
		stScroll.ScrollBarImageColor3 = p.Accent
		stScroll.ScrollingDirection = Enum.ScrollingDirection.X
		stScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
		stScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
		stScroll.LayoutOrder = 2
		stScroll.ZIndex = 25
		C.ListLayout(stScroll, 8, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
		C.Padding(stScroll, 2, 4, 2, 4)

		local addItem = Instance.new("TextButton", stScroll)
		addItem.Size = UDim2.new(0, 54, 0, 62)
		addItem.BackgroundTransparency = 1
		addItem.Text = ""
		addItem.LayoutOrder = 1
		addItem.ZIndex = 26

		local addRing = Instance.new("Frame", addItem)
		addRing.Size = UDim2.new(0, 40, 0, 40)
		addRing.Position = UDim2.new(0.5, -20, 0, 3)
		addRing.BackgroundColor3 = p.SurfaceElev
		addRing.ZIndex = 27
		C.Corner(addRing, Z100.Theme.Tokens.Radius.Pill)
		C.Stroke(addRing, p.Accent, 1.8, 0.15)

		local addPlus = Instance.new("TextLabel", addRing)
		addPlus.Size = UDim2.new(1, 0, 1, 0)
		addPlus.BackgroundTransparency = 1
		addPlus.Font = Z100.Theme.Tokens.Fonts.Heading
		addPlus.TextSize = 18
		addPlus.TextColor3 = p.Accent
		addPlus.Text = "+"
		addPlus.ZIndex = 28

		local addLbl = Instance.new("TextLabel", addItem)
		addLbl.Size = UDim2.new(1, 0, 0, 13)
		addLbl.Position = UDim2.new(0, 0, 1, -14)
		addLbl.BackgroundTransparency = 1
		addLbl.Font = Z100.Theme.Tokens.Fonts.Title
		addLbl.TextSize = 9
		addLbl.TextColor3 = p.TextSecondary
		addLbl.Text = "Add Story"
		addLbl.ZIndex = 27

		addItem.MouseButton1Click:Connect(function()
			Z100.Router.Navigate("StoryEditor")
		end)

		-- Placeholder container for async Suggested People
		local sugHost = Instance.new("Frame", scroll)
		sugHost.Name = "SuggestedHost"
		sugHost.Size = UDim2.new(1, 0, 0, 0)
		sugHost.AutomaticSize = Enum.AutomaticSize.Y
		sugHost.BackgroundTransparency = 1
		sugHost.LayoutOrder = 4
		sugHost.ZIndex = 24
		C.ListLayout(sugHost, 8)

		-- ================================================================= --
		-- 4. PREMIUM PROMO BANNER (Rs.799 VIP BUNDLE & Rs.1500 BROADCAST PASS)
		-- ================================================================= --
		if not (hasBundle and hasBroadcast) then
			local promo = C.Card(scroll, {
				Name = "HomePremiumPromo",
				LayoutOrder = 5,
				BackgroundColor3 = p.IsLight and Color3.fromRGB(255, 248, 232) or Color3.fromRGB(22, 17, 10),
				StrokeColor = p.Gold,
				StrokeThickness = 1.4,
				ZIndex = 24,
			})

			local pTitle = Instance.new("TextLabel", promo)
			pTitle.Size = UDim2.new(1, 0, 0, 20)
			pTitle.BackgroundTransparency = 1
			pTitle.Font = Z100.Theme.Tokens.Fonts.Heading
			pTitle.TextSize = 12
			pTitle.TextXAlignment = Enum.TextXAlignment.Left
			pTitle.ClipsDescendants = true
			pTitle.Text = "UPGRADE TO ZAYN VIP & SERVER RADIO"
			pTitle.LayoutOrder = 1
			pTitle.ZIndex = 25
			if p.IsLight then
				pTitle.TextColor3 = Color3.fromRGB(180, 118, 8)
			else
				Z100.Anim.ApplyGradientText(pTitle, Color3.fromRGB(255, 228, 95), Color3.fromRGB(255, 148, 30))
			end

			local pSub = Instance.new("TextLabel", promo)
			pSub.Size = UDim2.new(1, 0, 0, 0)
			pSub.AutomaticSize = Enum.AutomaticSize.Y
			pSub.BackgroundTransparency = 1
			pSub.Font = Z100.Theme.Tokens.Fonts.Body
			pSub.TextSize = 10
			pSub.TextColor3 = p.IsLight and Color3.fromRGB(94, 72, 34) or Color3.fromRGB(222, 206, 170)
			pSub.TextWrapped = true
			pSub.TextXAlignment = Enum.TextXAlignment.Left
			pSub.LayoutOrder = 2
			pSub.ZIndex = 25
			pSub.Text = string.format(
				"Unlock all 16 Luxury VIP Decorations & 15 Themes for Rs.%d (Rs.300 each), or Broadcast Live Synced Songs to Your Server for Rs.%d! (Music Studio & Story Music are FREE!)",
				bundlePrice, broadcastPrice
			)

			local btnRow = Instance.new("Frame", promo)
			btnRow.Size = UDim2.new(1, 0, 0, 30)
			btnRow.BackgroundTransparency = 1
			btnRow.LayoutOrder = 3
			btnRow.ZIndex = 25

			C.Button(btnRow, {
				Size = UDim2.new(0.49, 0, 1, 0),
				Variant = "gold",
				Text = "VIP Bundle Rs." .. tostring(bundlePrice),
				TextSize = 10,
				ZIndex = 26,
				OnClick = function() Z100.Router.OpenStore("Bundle") end,
			})
			C.Button(btnRow, {
				Size = UDim2.new(0.49, 0, 1, 0),
				Position = UDim2.new(0.51, 0, 0, 0),
				Variant = "primary",
				Text = "Radio Pass Rs." .. tostring(broadcastPrice),
				TextSize = 10,
				ZIndex = 26,
				OnClick = function() Z100.Router.OpenStore("MusicPass") end,
			})
		end

		-- ================================================================= --
		-- 5. BACKGROUND HYDRATION (STORIES, PROFILE REFRESH & SUGGESTED)
		-- ================================================================= --
		task.spawn(function()
			local myProf = Backend.FetchProfile(Z100.MyUid, false)
			if homeRenderSeq == mySeq and myProf and wText and wText.Parent then
				wText.Text = Util.RichFont("Welcome back,", p.TextSecondary, 9)
					.. "\n<b>" .. Util.RichFont(myProf.displayName or Z100.Player.DisplayName, p.TextPrimary, 13) .. "</b>"
					.. "\n" .. Util.RichFont("@" .. Z100.MyName, p.TextMuted, 9)
				Util.LoadAvatarHeadshot(avImg, Z100.MyUid, myProf.customAvatar)
				if myProf.decoration and myProf.decoration ~= "none" then
					Z100.Anim.ApplyAvatarDecoration(avWrap, myProf.decoration, true)
				end
			end

			local storyBuckets = Backend.FetchStoriesFeed()
			if homeRenderSeq == mySeq and stScroll and stScroll.Parent then
				for idx, bucket in ipairs(storyBuckets) do
					local acc = Util.GetAccountByUid(bucket.uid)
					local prof = State.Profiles[bucket.uid]

					local item = Instance.new("TextButton", stScroll)
					item.Size = UDim2.new(0, 54, 0, 62)
					item.BackgroundTransparency = 1
					item.Text = ""
					item.LayoutOrder = idx + 1
					item.ZIndex = 26

					local avHold = Instance.new("Frame", item)
					avHold.Size = UDim2.new(0, 40, 0, 40)
					avHold.Position = UDim2.new(0.5, -20, 0, 3)
					avHold.BackgroundColor3 = p.BgRoot
					avHold.ZIndex = 27
					C.Corner(avHold, Z100.Theme.Tokens.Radius.Pill)

					local img = Instance.new("ImageLabel", avHold)
					img.Size = UDim2.new(1, -4, 1, -4)
					img.Position = UDim2.new(0.5, 0, 0.5, 0)
					img.AnchorPoint = Vector2.new(0.5, 0.5)
					img.BackgroundTransparency = 1
					img.ScaleType = Enum.ScaleType.Crop
					img.ZIndex = 28
					C.Corner(img, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(img, bucket.uid, prof and prof.customAvatar)
					Z100.Anim.ApplyStoryRing(avHold, bucket.ring)

					local uLbl = Instance.new("TextLabel", item)
					uLbl.Size = UDim2.new(1, 0, 0, 13)
					uLbl.Position = UDim2.new(0, 0, 1, -14)
					uLbl.BackgroundTransparency = 1
					uLbl.Font = Z100.Theme.Tokens.Fonts.Title
					uLbl.TextSize = 9
					uLbl.TextColor3 = p.TextPrimary
					uLbl.ClipsDescendants = true
					uLbl.Text = (bucket.uid == Z100.MyUid) and "Your Story" or acc.DisplayName
					uLbl.ZIndex = 27

					item.MouseButton1Click:Connect(function()
						if Z100.Stories.OpenViewer then
							Z100.Stories.OpenViewer(bucket.uid, bucket.stories, 1)
						end
					end)
				end
			end

			Backend.FetchGraph(Z100.MyUid, false)
			local suggested = Backend.FetchSuggestedUsers(5)
			if homeRenderSeq == mySeq and #suggested > 0 and sugHost and sugHost.Parent then
				local sugCard = C.Card(sugHost, {
					Name = "HomeSuggestedUsers",
					LayoutOrder = 1,
					ZIndex = 24,
				})
				C.SectionHeader(sugCard, "Suggested People", "Online & ZAYN members", 1)

				for idx, u in ipairs(suggested) do
					local isFol = Backend.IsFollowing(u.uid)
					local row = Instance.new("Frame", sugCard)
					row.Size = UDim2.new(1, 0, 0, 42)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = idx + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local av = Instance.new("ImageButton", row)
					av.Size = UDim2.new(0, 28, 0, 28)
					av.Position = UDim2.new(0, 7, 0.5, -14)
					av.BackgroundColor3 = p.BgRoot
					av.ScaleType = Enum.ScaleType.Crop
					av.ZIndex = 26
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, u.uid)
					av.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(u.uid) end)

					local lbl = Instance.new("TextButton", row)
					lbl.Size = UDim2.new(1, -120, 1, -4)
					lbl.Position = UDim2.new(0, 42, 0, 2)
					lbl.BackgroundTransparency = 1
					lbl.Font = Z100.Theme.Tokens.Fonts.Body
					lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary
					lbl.TextXAlignment = Enum.TextXAlignment.Left
					lbl.ClipsDescendants = true
					lbl.RichText = true
					lbl.ZIndex = 26
					local badgeTxt = u.inServer and (" " .. Util.RichFont("[Online]", p.Success, 9)) or ""
					lbl.Text = "<b>" .. Util.EscapeRichText(u.displayName) .. "</b>" .. badgeTxt .. "\n"
						.. Util.RichFont("@" .. u.username, p.TextMuted, 9)
					lbl.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(u.uid) end)

					local busyFol = false
					local fBtn
					fBtn = C.Button(row, {
						Size = UDim2.new(0, 68, 0, 26),
						Position = UDim2.new(1, -74, 0.5, -13),
						Variant = isFol and "secondary" or "primary",
						Text = isFol and "Following" or "+ Follow",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function()
							if busyFol then return end
							busyFol = true
							if fBtn and fBtn.Parent then fBtn.Text = "..." end
							task.spawn(function()
								local ok, msg = isFol and Backend.UnfollowUser(u.uid) or Backend.FollowUser(u.uid)
								if ok then
									isFol = not isFol
								end
								if fBtn and fBtn.Parent then
									fBtn.Text = isFol and "Following" or "+ Follow"
									fBtn.BackgroundColor3 = isFol and p.Card or p.Accent
								end
								busyFol = false
								Z100.UI.ShowToast(ok and "Social" or "Notice", msg, p.Accent, u.uid)
							end)
						end,
					})
				end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION B : SAME-SERVER ZERO-DRIFT BROADCAST MUSIC SCREEN (Rs.1500/ADM)]
	-- ===================================================================== --
	function Z100.Screens.RenderBroadcastMusic(host)
		if not host or not host.Parent then return end

		local p = Z100.Theme.Get()
		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "SERVER RADIO" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Same-Server Zero-Drift Music Sync" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_BroadcastMusicScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = Color3.fromRGB(0, 225, 255)
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 24)

		-- 1. LIVE STATUS CARD (FOR ALL USERS IN THIS SERVER)
		local liveCard = C.Card(scroll, {
			Name = "BroadcastLiveStatus",
			LayoutOrder = 1,
			StrokeColor = Color3.fromRGB(0, 225, 255),
			ZIndex = 24,
		})

		local bc = State.ActiveBroadcastMusic
		local isLive = (type(bc) == "table" and bc.active == true)

		C.SectionHeader(liveCard, isLive and "ON AIR - SERVER SYNC" or "SERVER RADIO - STANDBY", isLive and ("Hosted by @" .. tostring(bc.by or "DJ")) or "No live server music playing right now", 1)

		local trackLbl = Instance.new("TextLabel", liveCard)
		trackLbl.Size = UDim2.new(1, 0, 0, 0)
		trackLbl.AutomaticSize = Enum.AutomaticSize.Y
		trackLbl.BackgroundTransparency = 1
		trackLbl.Font = Z100.Theme.Tokens.Fonts.Body
		trackLbl.TextSize = 11
		trackLbl.TextColor3 = p.TextPrimary
		trackLbl.TextXAlignment = Enum.TextXAlignment.Left
		trackLbl.TextWrapped = true
		trackLbl.RichText = true
		trackLbl.LayoutOrder = 2
		trackLbl.ZIndex = 25
		if isLive then
			trackLbl.Text = "<b>Now Playing: " .. Util.EscapeRichText(tostring(bc.title or "Server Broadcast Track")) .. "</b>\n"
				.. Util.RichFont(tostring(bc.artist or "Server Radio") .. " | Started " .. Util.TimeAgo(bc.startedAt), p.TextSecondary, 9)
		else
			trackLbl.Text = Util.RichFont("When a DJ or Admin starts a song, ALL script users in THIS server lock onto the exact same second & lyric line automatically.", p.TextSecondary, 10)
		end

		C.ToggleRow(liveCard, "Hear Server Radio", "Auto-play synced music in this server", State.Prefs.BroadcastMusicEnabled, 3, function(v)
			State.Prefs.BroadcastMusicEnabled = v
			Util.SavePrefs()
			if not v then
				Z100.BroadcastMusic.StopLocal()
			elseif isLive then
				State.LastBroadcastMusicId = ""
				Z100.BroadcastMusic.PlayIncoming(bc)
			end
		end)

		if isLive then
			C.Button(liveCard, {
				Height = 30,
				Variant = "danger",
				Text = "Mute Current Server Radio Locally",
				TextSize = 10,
				LayoutOrder = 4,
				ZIndex = 25,
				OnClick = function()
					State.BroadcastMusicMutedLocally = true
					Z100.BroadcastMusic.StopLocal()
					Z100.Router.Navigate("BroadcastMusic", nil, true)
				end,
			})
		end

		-- 2. BROADCAST DJ DECK (OWNER ADMIN OR Rs.1500 BROADCAST PASS HOLDERS)
		local canBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
		local passPrice = Backend.GetBroadcastPassPrice()

		if canBroadcast then
			local admCard = C.Card(scroll, {
				Name = "BroadcastDJControls",
				LayoutOrder = 2,
				StrokeColor = p.Gold,
				ZIndex = 24,
			})
			C.SectionHeader(admCard, "Server Radio DJ Deck", "Same Server Only — everyone hears the exact same line!", 1)

			local _, qBox = C.TextInput(admCard, {
				Placeholder = "Song name, YouTube URL, or 11-char videoId...",
				LayoutOrder = 2,
				ZIndex = 25,
			})

			local _, volBox = C.TextInput(admCard, {
				Placeholder = "Broadcast Volume 10-100 (default 70)",
				Text = "70",
				LayoutOrder = 3,
				ZIndex = 25,
			})

			local btnRow = Instance.new("Frame", admCard)
			btnRow.Size = UDim2.new(1, 0, 0, 32)
			btnRow.BackgroundTransparency = 1
			btnRow.LayoutOrder = 4
			btnRow.ZIndex = 25

			C.Button(btnRow, {
				Size = UDim2.new(0.56, -2, 1, 0),
				BackgroundColor3 = Color3.fromRGB(0, 212, 168),
				TextColor3 = Color3.fromRGB(8, 18, 18),
				Text = "SYNC & BROADCAST",
				TextSize = 10,
				ZIndex = 26,
				OnClick = function()
					local q = qBox.Text:match("^%s*(.-)%s*$") or ""
					if q == "" then
						Z100.UI.ShowToast("Missing Song", "Enter a song name or YouTube URL first.", p.Warning)
						return
					end
					local vol = math.clamp(tonumber(volBox.Text) or 70, 10, 100)
					task.spawn(function()
						Z100.UI.ShowToast("Syncing Server...", "Pre-caching & locking beat for all users in this server...", Color3.fromRGB(0, 235, 195))
						local ok, msg = Z100.BroadcastMusic.AdminStart(q, vol)
						Z100.UI.ShowToast(ok and "Server Radio LIVE" or "Error", msg, ok and p.Success or p.Danger)
						if ok then Z100.Router.Navigate("BroadcastMusic", nil, true) end
					end)
				end,
			})

			C.Button(btnRow, {
				Size = UDim2.new(0.44, -2, 1, 0),
				Position = UDim2.new(0.56, 4, 0, 0),
				Variant = "danger",
				Text = "STOP ALL",
				TextSize = 10,
				ZIndex = 26,
				OnClick = function()
					task.spawn(function()
						local ok, msg = Z100.BroadcastMusic.AdminStop()
						Z100.UI.ShowToast(ok and "Stopped" or "Error", msg, p.Danger)
						Z100.Router.Navigate("BroadcastMusic", nil, true)
					end)
				end,
			})
		else
			local lockCard = C.Card(scroll, {
				Name = "BroadcastPassLock",
				LayoutOrder = 2,
				BackgroundColor3 = p.IsLight and Color3.fromRGB(232, 248, 246) or Color3.fromRGB(11, 16, 26),
				StrokeColor = Color3.fromRGB(0, 232, 192),
				ZIndex = 24,
			})
			C.SectionHeader(lockCard, "Want to Broadcast Songs Live?", "Rs." .. tostring(passPrice) .. " One-Time Broadcast Pass", 1)

			local info = Instance.new("TextLabel", lockCard)
			info.Size = UDim2.new(1, 0, 0, 0)
			info.AutomaticSize = Enum.AutomaticSize.Y
			info.BackgroundTransparency = 1
			info.Font = Z100.Theme.Tokens.Fonts.Body
			info.TextSize = 10
			info.TextColor3 = p.TextSecondary
			info.TextWrapped = true
			info.TextXAlignment = Enum.TextXAlignment.Left
			info.Text = "Listening to Music Studio & adding Story Music is 100% FREE. To broadcast live synced YouTube music to all script users in your server, unlock the Rs." .. tostring(passPrice) .. " Broadcast Pass!"
			info.LayoutOrder = 2
			info.ZIndex = 25

			C.Button(lockCard, {
				Height = 32,
				BackgroundColor3 = Color3.fromRGB(0, 215, 172),
				TextColor3 = Color3.fromRGB(8, 18, 18),
				Text = "BUY BROADCAST PASS - Rs." .. tostring(passPrice),
				TextSize = 10,
				LayoutOrder = 3,
				ZIndex = 25,
				OnClick = function() Z100.Router.OpenStore("MusicPass") end,
			})
		end
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 9 / 15 : ZERO-GLITCH 400x380 PROFILE SCREEN & FOLLOWERS/FOLLOWING
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend

	local profileRenderSeq = 0
	local followModalSeq = 0

	-- ===================================================================== --
	-- [SECTION A : COMPACT FOLLOWERS / FOLLOWING / REQUESTS POPUP OVERLAY]
	-- ===================================================================== --
	local function renderFollowModalRow(scroll, uidStr, modeTab, isMyProf, themeObj, orderIdx, onRefresh)
		local acc = Util.GetAccountByUid(uidStr)
		local isMeRow = (uidStr == Z100.MyUid)
		local isFollowing = (not isMeRow) and Backend.IsFollowing(uidStr)
		local isMutual = (not isMeRow) and Backend.IsMutual(uidStr)
		local isOnline = Backend.IsOnlineCached(uidStr)

		local row = Instance.new("Frame", scroll)
		row.Name = "FollowRow_" .. uidStr
		row.Size = UDim2.new(1, -2, 0, 46)
		row.BackgroundColor3 = themeObj.cardBg
		row.BorderSizePixel = 0
		row.ClipsDescendants = true
		row.LayoutOrder = orderIdx
		row.ZIndex = scroll.ZIndex + 1
		C.Corner(row, Z100.Theme.Tokens.Radius.SM)
		C.Stroke(row, isMutual and themeObj.accent or Color3.fromRGB(56, 52, 82), 1.0, isMutual and 0.25 or 0.55)

		local avWrap = Instance.new("Frame", row)
		avWrap.Size = UDim2.new(0, 32, 0, 32)
		avWrap.Position = UDim2.new(0, 7, 0.5, -16)
		avWrap.BackgroundColor3 = themeObj.bg1
		avWrap.ZIndex = row.ZIndex + 1
		C.Corner(avWrap, Z100.Theme.Tokens.Radius.Pill)

		local avImg = Instance.new("ImageLabel", avWrap)
		avImg.Size = UDim2.new(1, -2, 1, -2)
		avImg.Position = UDim2.new(0.5, 0, 0.5, 0)
		avImg.AnchorPoint = Vector2.new(0.5, 0.5)
		avImg.BackgroundTransparency = 1
		avImg.ScaleType = Enum.ScaleType.Crop
		avImg.ZIndex = avWrap.ZIndex + 1
		C.Corner(avImg, Z100.Theme.Tokens.Radius.Pill)

		local cachedProf = State.Profiles[uidStr]
		Util.LoadAvatarHeadshot(avImg, uidStr, cachedProf and cachedProf.customAvatar)
		if cachedProf and cachedProf.decoration and cachedProf.decoration ~= "none" then
			Z100.Anim.ApplyAvatarDecoration(avWrap, cachedProf.decoration, true)
		end

		local dot = Instance.new("Frame", avWrap)
		dot.Size = UDim2.new(0, 8, 0, 8)
		dot.Position = UDim2.new(1, -7, 1, -7)
		dot.BackgroundColor3 = isOnline and Color3.fromRGB(16, 212, 142) or Color3.fromRGB(110, 114, 134)
		dot.BorderSizePixel = 0
		dot.ZIndex = avWrap.ZIndex + 4
		C.Corner(dot, Z100.Theme.Tokens.Radius.Pill)

		local openBtn = Instance.new("TextButton", row)
		openBtn.Size = UDim2.new(1, -142, 1, 0)
		openBtn.Position = UDim2.new(0, 44, 0, 0)
		openBtn.BackgroundTransparency = 1
		openBtn.Text = ""
		openBtn.ZIndex = row.ZIndex + 1
		openBtn.MouseButton1Click:Connect(function()
			local host = Z100.UI.ModalLayer or Z100.UI.MainFrame
			if host and host:FindFirstChild("ZaynV100_FollowModal") then
				host.ZaynV100_FollowModal:Destroy()
			end
			Z100.Router.OpenProfile(uidStr)
		end)

		local nLbl = Instance.new("TextLabel", openBtn)
		nLbl.Size = UDim2.new(1, 0, 0, 16)
		nLbl.Position = UDim2.new(0, 0, 0, 6)
		nLbl.BackgroundTransparency = 1
		nLbl.Font = Z100.Theme.Tokens.Fonts.Title
		nLbl.TextSize = 11
		nLbl.TextColor3 = themeObj.textColor
		nLbl.TextXAlignment = Enum.TextXAlignment.Left
		nLbl.ClipsDescendants = true
		nLbl.Text = acc.DisplayName .. (isMutual and " [Mutual]" or "")
		nLbl.ZIndex = openBtn.ZIndex + 1

		local uLbl = Instance.new("TextLabel", openBtn)
		uLbl.Size = UDim2.new(1, 0, 0, 13)
		uLbl.Position = UDim2.new(0, 0, 0, 24)
		uLbl.BackgroundTransparency = 1
		uLbl.Font = Z100.Theme.Tokens.Fonts.Body
		uLbl.TextSize = 9
		uLbl.TextColor3 = themeObj.subText
		uLbl.TextXAlignment = Enum.TextXAlignment.Left
		uLbl.ClipsDescendants = true
		uLbl.Text = "@" .. acc.Username
		uLbl.ZIndex = openBtn.ZIndex + 1

		if not acc.Verified then
			task.spawn(function()
				local res = Util.ResolveUser(uidStr)
				if res and nLbl and nLbl.Parent then
					nLbl.Text = res.DisplayName .. (isMutual and " [Mutual]" or "")
					uLbl.Text = "@" .. res.Username
				end
			end)
		end

		local actWrap = Instance.new("Frame", row)
		actWrap.Size = UDim2.new(0, 92, 1, 0)
		actWrap.Position = UDim2.new(1, -96, 0, 0)
		actWrap.BackgroundTransparency = 1
		actWrap.ZIndex = row.ZIndex + 1
		C.ListLayout(actWrap, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Right, Enum.VerticalAlignment.Center)

		local rowBusy = false
		local function miniBtn(txt, w, col, txtCol, cb)
			return C.Button(actWrap, {
				Size = UDim2.new(0, w, 0, 24),
				BackgroundColor3 = col,
				TextColor3 = txtCol or Color3.fromRGB(255, 255, 255),
				Text = txt,
				TextSize = 9,
				ZIndex = actWrap.ZIndex + 1,
				OnClick = function()
					if rowBusy then return end
					rowBusy = true
					task.spawn(function()
						pcall(cb)
						rowBusy = false
					end)
				end,
			})
		end

		if modeTab == "Requests" and isMyProf then
			miniBtn("Accept", 48, Color3.fromRGB(16, 185, 125), nil, function()
				local ok, msg = Backend.AcceptFollowRequest(uidStr)
				Z100.UI.ShowToast(ok and "Accepted" or "Notice", msg, themeObj.accent, uidStr)
				onRefresh()
			end)
			miniBtn("X", 24, Color3.fromRGB(190, 44, 58), nil, function()
				Backend.DeclineFollowRequest(uidStr)
				onRefresh()
			end)
		elseif modeTab == "Followers" and isMyProf then
			if not isFollowing then
				miniBtn("+Back", 40, themeObj.buttonBg, themeObj.buttonText, function()
					local ok, msg = Backend.FollowUser(uidStr)
					Z100.UI.ShowToast(ok and "Followed" or "Notice", msg, themeObj.accent, uidStr)
					onRefresh()
				end)
			end
			miniBtn("Remove", 44, Color3.fromRGB(175, 42, 58), nil, function()
				local _, msg = Backend.RemoveFollower(uidStr)
				Z100.UI.ShowToast("Removed", msg, Color3.fromRGB(235, 65, 80), uidStr)
				onRefresh()
			end)
		elseif modeTab == "Following" and isMyProf then
			miniBtn("Unfollow", 62, Color3.fromRGB(170, 44, 58), nil, function()
				Backend.UnfollowUser(uidStr)
				onRefresh()
			end)
		elseif not isMeRow then
			miniBtn(
				isFollowing and "Following" or "+ Follow",
				62,
				isFollowing and Color3.fromRGB(56, 54, 78) or themeObj.buttonBg,
				isFollowing and Color3.fromRGB(240, 240, 250) or themeObj.buttonText,
				function()
					local ok, msg = isFollowing and Backend.UnfollowUser(uidStr) or Backend.FollowUser(uidStr)
					Z100.UI.ShowToast(ok and "Social" or "Notice", msg, themeObj.accent, uidStr)
					onRefresh()
				end
			)
		end
	end

	function Z100.UI.OpenFollowModal(targetUid, initialTab)
		local uidStr = Util.NormalizeUid(targetUid or State.ViewingProfileUid) or Z100.MyUid
		local isMyProf = (uidStr == Z100.MyUid)
		local prof = State.Profiles[uidStr]
		local themeObj = Z100.Catalog.ResolveProfileTheme(prof and prof.theme)
		local activeTab = initialTab or "Followers"

		local modal = C.OpenModal({
			Name = "ZaynV100_FollowModal",
			Title = "@" .. tostring(prof and prof.username or Util.GetAccountByUid(uidStr).Username) .. " | Connections",
			Width = 350,
			FixedHeight = 310,
			AccentColor = themeObj.accent,
			UseList = false,
			OnClose = function()
				if State.ActiveScreen == "Profile" and Z100.Router.RefreshCurrent then
					Z100.Router.RefreshCurrent()
				end
			end,
		})
		if not modal then return end

		local tabHost = Instance.new("Frame", modal.Body)
		tabHost.Size = UDim2.new(1, 0, 0, 34)
		tabHost.BackgroundTransparency = 1
		tabHost.ZIndex = modal.Body.ZIndex + 1

		local scroll = Instance.new("ScrollingFrame", modal.Body)
		scroll.Size = UDim2.new(1, 0, 1, -40)
		scroll.Position = UDim2.new(0, 0, 0, 40)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 2
		scroll.ScrollBarImageColor3 = themeObj.accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = modal.Body.ZIndex + 1
		local sLay = C.ListLayout(scroll, 5)
		C.AttachAutoCanvas(scroll, sLay, 10)

		local function populate()
			followModalSeq = followModalSeq + 1
			local tok = followModalSeq

			for _, ch in ipairs(tabHost:GetChildren()) do ch:Destroy() end
			local rCnt = Util.CountKeys(State.Requests)
			local tabs = isMyProf and {
				{ Id = "Followers", Label = "Followers", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
				{ Id = "Following", Label = "Following", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
				{ Id = "Requests",  Label = rCnt > 0 and ("Reqs (" .. rCnt .. ")") or "Requests", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
			} or {
				{ Id = "Followers", Label = "Followers", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
				{ Id = "Following", Label = "Following", Color = themeObj.accent, ActiveText = Color3.fromRGB(12, 12, 18) },
			}

			C.TabBar(tabHost, tabs, activeTab, 1, function(newTab)
				activeTab = newTab
				populate()
			end)

			for _, ch in ipairs(scroll:GetChildren()) do
				if not ch:IsA("UIListLayout") then ch:Destroy() end
			end
			local skel = C.LoadingSkeleton(scroll, 3, 42, 1)

			task.spawn(function()
				Backend.FetchGraph(Z100.MyUid, true)
				if not isMyProf then Backend.FetchGraph(uidStr, true) end

				local uids = {}
				if activeTab == "Followers" then
					for k, v in pairs(State.Followers[uidStr] or {}) do if v then table.insert(uids, tostring(k)) end end
				elseif activeTab == "Following" then
					for k, v in pairs(State.Following[uidStr] or {}) do if v then table.insert(uids, tostring(k)) end end
				elseif activeTab == "Requests" and isMyProf then
					local reqs = Backend.FetchMyRequests()
					for k, v in pairs(reqs) do
						if type(v) == "table" then
							if v.username then Util.RegisterAccount(v.username, v.displayName or v.username, tonumber(k) or 1) end
							table.insert(uids, tostring(k))
						end
					end
				end

				if followModalSeq ~= tok or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				if #uids == 0 then
					C.EmptyState(scroll, "--", "No " .. activeTab, activeTab == "Requests" and "No pending follow requests." or ("No users in " .. activeTab .. " yet."), nil, nil, 1)
					return
				end

				for idx, uId in ipairs(uids) do
					renderFollowModalRow(scroll, uId, activeTab, isMyProf, themeObj, idx, populate)
				end
			end)
		end

		populate()
	end

	-- ===================================================================== --
	-- [SECTION B : ZERO-GLITCH 400x380 PROFILE SCREEN (STABLE SCROLL)]
	-- ===================================================================== --
	function Z100.Screens.RenderProfile(host, targetUid)
		if not host or not host.Parent then return end

		profileRenderSeq = profileRenderSeq + 1
		local mySeq = profileRenderSeq
		local uidStr = Util.NormalizeUid(targetUid or State.ViewingProfileUid) or Z100.MyUid
		State.ViewingProfileUid = uidStr

		local p = Z100.Theme.Get()

		-- Root Wrapper with full theme background
		local root = Instance.new("Frame", host)
		root.Name = "ZaynV100_ProfileRoot"
		root.Size = UDim2.new(1, 0, 1, 0)
		root.BackgroundColor3 = p.BgRoot
		root.BorderSizePixel = 0
		root.ClipsDescendants = true
		root.ZIndex = 22

		local pageBgGrad = Instance.new("UIGradient", root)
		pageBgGrad.Rotation = 135
		pageBgGrad.Color = ColorSequence.new(p.BgGradA, p.BgGradB)

		-- 1. PINNED TOP USER LOOKUP BAR (NEVER overlaps avatar or shifts down!)
		local findCard = Instance.new("Frame", root)
		findCard.Name = "PinnedProfileSearch"
		findCard.Size = UDim2.new(1, -20, 0, 32)
		findCard.Position = UDim2.new(0, 10, 0, 8)
		findCard.BackgroundColor3 = p.Card
		findCard.BorderSizePixel = 0
		findCard.ClipsDescendants = true
		findCard.ZIndex = 28
		C.Corner(findCard, Z100.Theme.Tokens.Radius.SM)
		local findStroke = C.Stroke(findCard, p.Border, 1.0, 0.4)

		local findBox = Instance.new("TextBox", findCard)
		findBox.Size = UDim2.new(1, -66, 1, 0)
		findBox.Position = UDim2.new(0, 10, 0, 0)
		findBox.BackgroundTransparency = 1
		findBox.Font = Z100.Theme.Tokens.Fonts.Body
		findBox.TextSize = 10
		findBox.TextColor3 = p.TextPrimary
		findBox.PlaceholderText = "Search profile by Username or UserId..."
		findBox.PlaceholderColor3 = p.TextMuted
		findBox.TextXAlignment = Enum.TextXAlignment.Left
		findBox.ClearTextOnFocus = false
		findBox.Text = ""
		findBox.ZIndex = 29

		local goBtn
		local function doLookup()
			local q = findBox.Text:match("^%s*(.-)%s*$") or ""
			if q == "" then return end
			goBtn.Text = "..."
			task.spawn(function()
				local res = Util.ResolveUser(q)
				if goBtn and goBtn.Parent then goBtn.Text = "GO" end
				if res and res.UserId then
					Z100.Router.OpenProfile(res.UserId)
				else
					Z100.UI.ShowToast("Not Found", "No Roblox account matches '" .. q .. "'", Color3.fromRGB(235, 65, 80))
				end
			end)
		end

		goBtn = C.Button(findCard, {
			Size = UDim2.new(0, 50, 0, 24),
			Position = UDim2.new(1, -54, 0.5, -12),
			Variant = "primary",
			Text = "GO",
			TextSize = 9,
			ZIndex = 29,
			OnClick = doLookup,
		})
		findBox.FocusLost:Connect(function(enter) if enter then doLookup() end end)

		-- 2. STABLE SCROLLABLE PROFILE BODY (ZERO SNAP-BACK GLITCH)
		local scroll = Instance.new("ScrollingFrame", root)
		scroll.Name = "ZaynV100_ProfileScroll"
		scroll.Size = UDim2.new(1, 0, 1, -46)
		scroll.Position = UDim2.new(0, 0, 0, 46)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ScrollingDirection = Enum.ScrollingDirection.Y
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.AutomaticCanvasSize = Enum.AutomaticSize.None
		scroll.CanvasSize = UDim2.new(0, 0, 0, 320)
		scroll.ZIndex = 23

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 4, 10, 18, 10)

		-- Deadband Canvas Lock (Prevents animated FX from ever resetting scroll position!)
		local lockedCanvasH = 320
		local function syncProfileCanvas()
			if not scroll or not scroll.Parent then return end
			local targetH = math.max(260, math.floor(list.AbsoluteContentSize.Y + 26))
			if math.abs(targetH - lockedCanvasH) > 4 then
				lockedCanvasH = targetH
				local savedPos = scroll.CanvasPosition
				scroll.CanvasSize = UDim2.new(0, 0, 0, lockedCanvasH)
				local maxY = math.max(0, lockedCanvasH - scroll.AbsoluteWindowSize.Y)
				scroll.CanvasPosition = Vector2.new(0, math.clamp(savedPos.Y, 0, maxY))
			end
		end
		list:GetPropertyChangedSignal("AbsoluteContentSize"):Connect(syncProfileCanvas)

		local skel = C.LoadingSkeleton(scroll, 3, 64, 1)

		task.spawn(function()
			local isMe = (uidStr == Z100.MyUid)
			local prof = Backend.FetchProfile(uidStr, true)
			Backend.FetchGraph(Z100.MyUid, true)
			if not isMe then
				Backend.FetchGraph(uidStr, true)
			else
				Backend.FetchMyRequests()
			end
			local isOnline = Backend.FetchPresence(uidStr)
			local userStories = Backend.FetchUserStories(uidStr, true)
			local storyRingState = Backend.GetStoryRingState(uidStr)

			local isBlocked = (not isMe) and Backend.IsBlocked(uidStr)
			local isBlockedBy = (not isMe) and Backend.IsBlockedBy(uidStr)
			local isFollowing = (not isMe) and Backend.IsFollowing(uidStr)
			local isFollowedBy = (not isMe) and Backend.IsFollowedBy(uidStr)
			local hasPending = (not isMe) and (not isFollowing) and Backend.HasSentRequestTo(uidStr)

			if profileRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			if not prof then
				C.ErrorState(scroll, "Could not load this user's profile.", function()
					Z100.Router.OpenProfile(uidStr)
				end, 1)
				return
			end

			local themeObj = Z100.Catalog.ResolveProfileTheme(prof.theme)
			local isPaidTheme = (themeObj.id ~= "default_base")
			local followerCnt = Backend.GetFollowerCount(uidStr)
			local followingCnt = Backend.GetFollowingCount(uidStr)
			local isPrivateLocked = (not isMe) and prof.privacy and prof.privacy.isPrivate and (not isFollowing)
			local canViewLists = isMe or (not isPrivateLocked and not (prof.privacy and prof.privacy.hideLists))

			root.BackgroundColor3 = themeObj.bg1
			pageBgGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2)
			scroll.ScrollBarImageColor3 = themeObj.accent
			findCard.BackgroundColor3 = themeObj.cardBg
			findStroke.Color = themeObj.border1
			findBox.TextColor3 = themeObj.textColor
			findBox.PlaceholderColor3 = themeObj.subText
			goBtn.BackgroundColor3 = themeObj.buttonBg
			goBtn.TextColor3 = themeObj.buttonText

			if Z100.UI.HeaderTitle then
				Z100.UI.HeaderTitle.Text = isMe and "MY PROFILE" or ("@" .. tostring(prof.username))
			end
			if Z100.UI.HeaderSub then
				Z100.UI.HeaderSub.Text = isOnline and "Online Now" or "Offline"
			end

			-- FIXED-HEIGHT STABLE HERO CARD (Zero layout jitter when particles animate!)
			local heroHeight = isBlockedBy and 216 or 194
			local hero = Instance.new("Frame", scroll)
			hero.Name = "InstagramHeroCard"
			hero.Size = UDim2.new(1, 0, 0, heroHeight)
			hero.BackgroundColor3 = themeObj.cardBg
			hero.BorderSizePixel = 0
			hero.ClipsDescendants = true
			hero.Active = false
			hero.LayoutOrder = 1
			hero.ZIndex = 24
			C.Corner(hero, Z100.Theme.Tokens.Radius.MD)

			local hGrad = Instance.new("UIGradient", hero)
			hGrad.Rotation = 135
			hGrad.Color = ColorSequence.new(themeObj.bg1, themeObj.bg2)

			Z100.Anim.ApplyFullProfileEffects(hero, hGrad, themeObj, isPaidTheme)

			local content = Instance.new("Frame", hero)
			content.Size = UDim2.new(1, 0, 1, 0)
			content.BackgroundTransparency = 1
			content.Active = false
			content.ZIndex = 30
			C.ListLayout(content, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
			C.Padding(content, 12, 12, 12, 12)

			-- Identity Row
			local idRow = Instance.new("Frame", content)
			idRow.Size = UDim2.new(1, 0, 0, 74)
			idRow.BackgroundTransparency = 1
			idRow.LayoutOrder = 1
			idRow.ZIndex = 31

			local avHolder = Instance.new("Frame", idRow)
			avHolder.Name = "ProfileAvatarHolder"
			avHolder.Size = UDim2.new(0, 62, 0, 62)
			avHolder.Position = UDim2.new(0, 6, 0.5, -31)
			avHolder.BackgroundColor3 = themeObj.bg1
			avHolder.ZIndex = 32
			C.Corner(avHolder, Z100.Theme.Tokens.Radius.Pill)

			local avBtn = Instance.new("ImageButton", avHolder)
			avBtn.Size = UDim2.new(1, -4, 1, -4)
			avBtn.Position = UDim2.new(0.5, 0, 0.5, 0)
			avBtn.AnchorPoint = Vector2.new(0.5, 0.5)
			avBtn.BackgroundTransparency = 1
			avBtn.ScaleType = Enum.ScaleType.Crop
			avBtn.ZIndex = 33
			C.Corner(avBtn, Z100.Theme.Tokens.Radius.Pill)
			Util.LoadAvatarHeadshot(avBtn, uidStr, prof.customAvatar)

			if prof.decoration and prof.decoration ~= "none" then
				Z100.Anim.ApplyAvatarDecoration(avHolder, prof.decoration, false)
			else
				C.Stroke(avHolder, themeObj.border1, 2.0, 0.08)
			end

			if storyRingState ~= "none" then
				Z100.Anim.ApplyStoryRing(avHolder, storyRingState)
			end

			avBtn.MouseButton1Click:Connect(function()
				if #userStories > 0 and Z100.Stories.OpenViewer then
					Z100.Stories.OpenViewer(uidStr, userStories, 1)
				elseif isMe then
					Z100.Router.Navigate("StoryEditor")
				else
					Z100.UI.ShowToast("No Active Story", "@" .. prof.username .. " has no active 24h story.", themeObj.accent, uidStr)
				end
			end)

			local oDot = Instance.new("Frame", avHolder)
			oDot.Size = UDim2.new(0, 12, 0, 12)
			oDot.Position = UDim2.new(1, -10, 1, -10)
			oDot.BackgroundColor3 = isOnline and Color3.fromRGB(16, 212, 142) or Color3.fromRGB(110, 114, 134)
			oDot.BorderSizePixel = 0
			oDot.ZIndex = 42
			C.Corner(oDot, Z100.Theme.Tokens.Radius.Pill)
			C.Stroke(oDot, themeObj.bg1, 1.5, 0)

			local textCol = Instance.new("Frame", idRow)
			textCol.Size = UDim2.new(1, -82, 1, 0)
			textCol.Position = UDim2.new(0, 80, 0, 0)
			textCol.BackgroundTransparency = 1
			textCol.ZIndex = 32

			local dispLbl = Instance.new("TextLabel", textCol)
			dispLbl.Size = UDim2.new(1, 0, 0, 22)
			dispLbl.Position = UDim2.new(0, 0, 0, 2)
			dispLbl.BackgroundTransparency = 1
			dispLbl.Font = Z100.Theme.Tokens.Fonts.Heading
			dispLbl.TextSize = 15
			dispLbl.TextXAlignment = Enum.TextXAlignment.Left
			dispLbl.ClipsDescendants = true
			dispLbl.Text = prof.displayName or prof.username
			dispLbl.ZIndex = 33
			if isPaidTheme then
				Z100.Anim.ApplyGradientText(dispLbl, themeObj.accent, themeObj.accent2)
			else
				dispLbl.TextColor3 = themeObj.textColor
			end

			local userLbl = Instance.new("TextLabel", textCol)
			userLbl.Size = UDim2.new(1, 0, 0, 15)
			userLbl.Position = UDim2.new(0, 0, 0, 25)
			userLbl.BackgroundTransparency = 1
			userLbl.Font = Z100.Theme.Tokens.Fonts.Body
			userLbl.TextSize = 10
			userLbl.TextColor3 = themeObj.subText
			userLbl.TextXAlignment = Enum.TextXAlignment.Left
			userLbl.ClipsDescendants = true
			userLbl.Text = "@" .. tostring(prof.username) .. (#userStories > 0 and " | Story Live" or "")
			userLbl.ZIndex = 33

			local badgeRow = Instance.new("Frame", textCol)
			badgeRow.Size = UDim2.new(1, 0, 0, 20)
			badgeRow.Position = UDim2.new(0, 0, 0, 44)
			badgeRow.BackgroundTransparency = 1
			badgeRow.ZIndex = 33
			C.ListLayout(badgeRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

			if type(prof.badges) == "table" then
				for idx, bKey in ipairs(prof.badges) do
					if idx <= 3 then Z100.Anim.CreateAnimatedBadge(badgeRow, bKey) end
				end
			end

			-- CLICKABLE FOLLOWERS & FOLLOWING COUNTERS
			local statsRow = Instance.new("Frame", content)
			statsRow.Size = UDim2.new(1, 0, 0, 38)
			statsRow.BackgroundTransparency = 1
			statsRow.LayoutOrder = 2
			statsRow.ZIndex = 31
			C.ListLayout(statsRow, 6, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

			local function makeCounterBox(lblTxt, countVal, modalTab, ord)
				local box = Instance.new("TextButton", statsRow)
				box.Size = UDim2.new(0.49, 0, 1, 0)
				box.BackgroundColor3 = themeObj.bg1
				box.BackgroundTransparency = 0.22
				box.AutoButtonColor = false
				box.ClipsDescendants = true
				box.Text = ""
				box.LayoutOrder = ord
				box.ZIndex = 32
				C.Corner(box, Z100.Theme.Tokens.Radius.SM)
				C.Stroke(box, themeObj.border1, 1.0, 0.45)

				local t = Instance.new("TextLabel", box)
				t.Size = UDim2.new(1, -10, 1, 0)
				t.Position = UDim2.new(0, 5, 0, 0)
				t.BackgroundTransparency = 1
				t.Font = Z100.Theme.Tokens.Fonts.Heading
				t.TextSize = 11
				t.TextColor3 = themeObj.textColor
				t.RichText = true
				t.Text = Util.RichFont(lblTxt .. ":", themeObj.accent, 10) .. "  " .. Util.EscapeRichText(Util.FormatNumber(countVal))
				t.ZIndex = 33

				box.MouseButton1Click:Connect(function()
					if not canViewLists then
						Z100.UI.ShowToast("Private List", "This user's connection list is private.", Color3.fromRGB(255, 184, 48), uidStr)
						return
					end
					Z100.UI.OpenFollowModal(uidStr, modalTab)
				end)
			end

			makeCounterBox("FOLLOWERS", followerCnt, "Followers", 1)
			makeCounterBox("FOLLOWING", followingCnt, "Following", 2)

			-- PRIMARY ACTION BUTTONS ROW (100% ROBLOX-SAFE TEXT — ZERO □ BOXES)
			local actRow = Instance.new("Frame", content)
			actRow.Size = UDim2.new(1, 0, 0, 32)
			actRow.BackgroundTransparency = 1
			actRow.LayoutOrder = 3
			actRow.ZIndex = 31
			C.ListLayout(actRow, 5, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

			if isMe then
				C.Button(actRow, {
					Size = UDim2.new(0.32, -3, 1, 0),
					BackgroundColor3 = themeObj.cardBg,
					TextColor3 = themeObj.textColor,
					Text = "Edit",
					TextSize = 10,
					LayoutOrder = 1,
					ZIndex = 32,
					OnClick = function() Z100.Router.Navigate("ProfileEditor") end,
				})
				C.Button(actRow, {
					Size = UDim2.new(0.36, -3, 1, 0),
					BackgroundColor3 = themeObj.buttonBg,
					TextColor3 = themeObj.buttonText,
					Text = "Themes",
					TextSize = 10,
					LayoutOrder = 2,
					ZIndex = 32,
					OnClick = function() Z100.Router.OpenStore("Themes") end,
				})
				local rCnt = Util.CountKeys(State.Requests)
				C.Button(actRow, {
					Size = UDim2.new(0.30, -3, 1, 0),
					BackgroundColor3 = Color3.fromRGB(48, 42, 78),
					TextColor3 = Color3.fromRGB(255, 255, 255),
					Text = "Reqs (" .. rCnt .. ")",
					TextSize = 10,
					LayoutOrder = 3,
					ZIndex = 32,
					OnClick = function() Z100.UI.OpenFollowModal(uidStr, "Requests") end,
				})
			else
				local fTxt, fBg, fTc = "+ Follow", themeObj.buttonBg, themeObj.buttonText
				if isFollowing then
					fTxt, fBg, fTc = "Following", Color3.fromRGB(54, 52, 76), Color3.fromRGB(242, 244, 255)
				elseif hasPending then
					fTxt, fBg, fTc = "Sent", Color3.fromRGB(192, 128, 28), Color3.fromRGB(255, 255, 255)
				elseif isFollowedBy then
					fTxt, fBg, fTc = "+ Back", Color3.fromRGB(157, 78, 255), Color3.fromRGB(255, 255, 255)
				end

				local busy = false
				local folBtn
				folBtn = C.Button(actRow, {
					Size = UDim2.new(0.32, -3, 1, 0),
					BackgroundColor3 = fBg,
					TextColor3 = fTc,
					Text = fTxt,
					TextSize = 10,
					LayoutOrder = 1,
					ZIndex = 32,
					OnClick = function()
						if busy then return end
						busy = true
						if folBtn and folBtn.Parent then folBtn.Text = "..." end
						task.spawn(function()
							local ok, msg
							if isFollowing then ok, msg = Backend.UnfollowUser(uidStr)
							elseif hasPending then ok, msg = Backend.CancelFollowRequest(uidStr)
							else ok, msg = Backend.FollowUser(uidStr) end
							Z100.UI.ShowToast(ok and "Social" or "Notice", msg, ok and themeObj.accent or Color3.fromRGB(235, 65, 80), uidStr)
							busy = false
							Z100.Router.OpenProfile(uidStr)
						end)
					end,
				})

				C.Button(actRow, {
					Size = UDim2.new(0.24, -3, 1, 0),
					BackgroundColor3 = Color3.fromRGB(16, 172, 122),
					TextColor3 = Color3.fromRGB(255, 255, 255),
					Text = "DM",
					TextSize = 10,
					LayoutOrder = 2,
					ZIndex = 32,
					OnClick = function()
						task.spawn(function()
							local ok, reason = Backend.CanMessageUser(uidStr)
							if not ok then
								Z100.UI.ShowToast("DM Restricted", reason, Color3.fromRGB(235, 65, 80), uidStr)
								return
							end
							Util.RegisterAccount(prof.username, prof.displayName, tonumber(uidStr) or 1)
							local key = prof.username:lower()
							State.Cache.DMs[key] = State.Cache.DMs[key] or {}
							State.ChatSubMode = "DM"
							State.ActiveDM = key
							Z100.Router.Navigate("Messages")
						end)
					end,
				})

				C.Button(actRow, {
					Size = UDim2.new(0.24, -3, 1, 0),
					BackgroundColor3 = isBlocked and Color3.fromRGB(48, 128, 198) or Color3.fromRGB(172, 40, 54),
					TextColor3 = Color3.fromRGB(255, 255, 255),
					Text = isBlocked and "Unblk" or "Block",
					TextSize = 9,
					LayoutOrder = 3,
					ZIndex = 32,
					OnClick = function()
						task.spawn(function()
							if isBlocked then Backend.UnblockUser(uidStr) else Backend.BlockUser(uidStr) end
							Z100.Router.OpenProfile(uidStr)
						end)
					end,
				})

				C.Button(actRow, {
					Size = UDim2.new(0.18, -2, 1, 0),
					BackgroundColor3 = Color3.fromRGB(78, 42, 58),
					TextColor3 = Color3.fromRGB(255, 255, 255),
					Text = "Report",
					TextSize = 9,
					LayoutOrder = 4,
					ZIndex = 32,
					OnClick = function()
						C.PromptDialog("Report @" .. prof.username, "Reason (spam, harassment, impersonation)...", "Submit", function(reason)
							local ok, errMsg = Backend.ReportUser(uidStr, reason)
							Z100.UI.ShowToast(ok and "Report Submitted" or "Error", ok and "Flagged for ZAYN Moderation." or errMsg, Color3.fromRGB(255, 184, 48), uidStr)
						end)
					end,
				})
			end

			if isBlockedBy then
				local blk = Instance.new("TextLabel", content)
				blk.Size = UDim2.new(1, 0, 0, 18)
				blk.BackgroundTransparency = 1
				blk.Font = Z100.Theme.Tokens.Fonts.Title
				blk.TextSize = 10
				blk.TextColor3 = Color3.fromRGB(255, 85, 95)
				blk.Text = "You cannot interact with this account."
				blk.LayoutOrder = 4
				blk.ZIndex = 32
			end

			-- PROFILE QUICK NAVIGATION STRIP (ZERO □ BOXES)
			local qStrip = Instance.new("Frame", scroll)
			qStrip.Size = UDim2.new(1, 0, 0, 38)
			qStrip.BackgroundColor3 = themeObj.cardBg
			qStrip.BorderSizePixel = 0
			qStrip.ClipsDescendants = true
			qStrip.LayoutOrder = 2
			qStrip.ZIndex = 25
			C.Corner(qStrip, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(qStrip, themeObj.border1, 1.0, 0.5)
			C.ListLayout(qStrip, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

			local qItems = {
				{ Text = "Story", Fn = function()
					if #userStories > 0 and Z100.Stories.OpenViewer then
						Z100.Stories.OpenViewer(uidStr, userStories, 1)
					else
						Z100.Router.Navigate(isMe and "StoryEditor" or "Stories")
					end
				end },
				{ Text = "Music", Fn = function() Z100.Router.Navigate("MusicStudio") end },
				{ Text = "Decor", Fn = function() Z100.Router.OpenStore("Decorations") end },
				{ Text = "Theme", Fn = function() Z100.Router.OpenStore("Themes") end },
				{ Text = "Store", Fn = function() Z100.Router.OpenStore("Bundle") end },
			}

			for i, qi in ipairs(qItems) do
				C.Button(qStrip, {
					Size = UDim2.new(0.188, 0, 0, 26),
					BackgroundColor3 = themeObj.bg1,
					TextColor3 = themeObj.textColor,
					Text = qi.Text,
					TextSize = 9,
					LayoutOrder = i,
					ZIndex = 26,
					OnClick = qi.Fn,
				})
			end

			task.defer(syncProfileCanvas)
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 10 / 15 : COMPACT 400x380 PROFILE EDITOR SCREEN (LIVE PREVIEW & PRIVACY)
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend

	local editorRenderSeq = 0

	function Z100.Screens.RenderProfileEditor(host)
		if not host or not host.Parent then return end

		editorRenderSeq = editorRenderSeq + 1
		local mySeq = editorRenderSeq
		local p = Z100.Theme.Get()

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_ProfileEditorScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local skel = C.LoadingSkeleton(scroll, 4, 56, 1)

		task.spawn(function()
			Backend.FetchEntitlements(Z100.MyUid, true)
			local prof = Backend.FetchProfile(Z100.MyUid, true)
			local blocks = Backend.FetchMyBlocks()

			if editorRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			if not prof then
				C.ErrorState(scroll, "Failed to load your profile data for editing.", function()
					Z100.Router.Navigate("ProfileEditor")
				end, 1)
				return
			end

			if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "EDIT PROFILE" end
			if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Identity, VIP cosmetics & privacy" end

			local draft = {
				displayName = prof.displayName or Z100.Player.DisplayName,
				customAvatar = prof.customAvatar or "",
				theme = prof.theme or "default_base",
				decoration = prof.decoration or "none",
				privacy = {
					isPrivate = prof.privacy and prof.privacy.isPrivate == true,
					allowFollows = not (prof.privacy and prof.privacy.allowFollows == false),
					hideLists = prof.privacy and prof.privacy.hideLists == true,
					dmPermission = (prof.privacy and prof.privacy.dmPermission) or "Everyone",
					storyPrivacy = (prof.privacy and prof.privacy.storyPrivacy) or "Public",
				},
			}

			-- ============================================================= --
			-- 1. LIVE ANIMATED APPEARANCE PREVIEW PANEL (400px Compact Fit)
			-- ============================================================= --
			local previewCard = Instance.new("Frame", scroll)
			previewCard.Name = "EditorLivePreview"
			previewCard.Size = UDim2.new(1, 0, 0, 86)
			previewCard.BackgroundColor3 = p.Card
			previewCard.BorderSizePixel = 0
			previewCard.ClipsDescendants = true
			previewCard.LayoutOrder = 1
			previewCard.ZIndex = 24
			C.Corner(previewCard, Z100.Theme.Tokens.Radius.MD)

			local pvGrad = Instance.new("UIGradient", previewCard)
			pvGrad.Rotation = 135

			local pvAvWrap = Instance.new("Frame", previewCard)
			pvAvWrap.Size = UDim2.new(0, 52, 0, 52)
			pvAvWrap.Position = UDim2.new(0, 12, 0.5, -26)
			pvAvWrap.BackgroundColor3 = p.BgRoot
			pvAvWrap.ZIndex = 28
			C.Corner(pvAvWrap, Z100.Theme.Tokens.Radius.Pill)

			local pvImg = Instance.new("ImageLabel", pvAvWrap)
			pvImg.Size = UDim2.new(1, -4, 1, -4)
			pvImg.Position = UDim2.new(0.5, 0, 0.5, 0)
			pvImg.AnchorPoint = Vector2.new(0.5, 0.5)
			pvImg.BackgroundTransparency = 1
			pvImg.ScaleType = Enum.ScaleType.Crop
			pvImg.ZIndex = 29
			C.Corner(pvImg, Z100.Theme.Tokens.Radius.Pill)

			local pvName = Instance.new("TextLabel", previewCard)
			pvName.Size = UDim2.new(1, -86, 0, 20)
			pvName.Position = UDim2.new(0, 76, 0, 14)
			pvName.BackgroundTransparency = 1
			pvName.Font = Z100.Theme.Tokens.Fonts.Heading
			pvName.TextSize = 14
			pvName.TextXAlignment = Enum.TextXAlignment.Left
			pvName.ClipsDescendants = true
			pvName.ZIndex = 28

			local pvMeta = Instance.new("TextLabel", previewCard)
			pvMeta.Size = UDim2.new(1, -86, 0, 34)
			pvMeta.Position = UDim2.new(0, 76, 0, 36)
			pvMeta.BackgroundTransparency = 1
			pvMeta.Font = Z100.Theme.Tokens.Fonts.Body
			pvMeta.TextSize = 9
			pvMeta.TextXAlignment = Enum.TextXAlignment.Left
			pvMeta.TextWrapped = true
			pvMeta.ClipsDescendants = true
			pvMeta.ZIndex = 28

			local function refreshLivePreview()
				local tObj = Z100.Catalog.ResolveProfileTheme(draft.theme)
				local dObj = Z100.Catalog.DecorationMap[draft.decoration]
				previewCard.BackgroundColor3 = tObj.bg1
				pvGrad.Color = ColorSequence.new(tObj.bg1, tObj.bg2)
				Z100.Anim.ApplyFullProfileEffects(previewCard, pvGrad, tObj, tObj.id ~= "default_base")
				Util.LoadAvatarHeadshot(pvImg, Z100.MyUid, draft.customAvatar)
				Z100.Anim.ApplyAvatarDecoration(pvAvWrap, draft.decoration, false)

				pvName.Text = (draft.displayName ~= "" and draft.displayName) or Z100.Player.DisplayName
				if tObj.id ~= "default_base" then
					Z100.Anim.ApplyGradientText(pvName, tObj.accent, tObj.accent2)
				else
					local oldG = pvName:FindFirstChild("V100TextGrad")
					if oldG then oldG:Destroy() end
					pvName.TextColor3 = tObj.textColor
				end

				pvMeta.TextColor3 = tObj.subText
				pvMeta.Text = string.format(
					"@%s (Roblox Identity Locked)\nDecor: %s | Theme: %s",
					Z100.MyName,
					dObj and dObj.name or "None",
					tObj.name
				)
			end
			refreshLivePreview()

			-- ============================================================= --
			-- 2. IDENTITY & PROFILE IMAGE SECTION
			-- ============================================================= --
			local idCard = C.Card(scroll, { Name = "EditorIdentityCard", LayoutOrder = 2, ZIndex = 24 })
			C.SectionHeader(idCard, "Identity & Profile Picture", "Display name & avatar asset", 1)

			C.TextInput(idCard, {
				Placeholder = "Display Name (max " .. tostring(Z100.Config.Limits.DisplayNameMax) .. " chars)...",
				Text = draft.displayName,
				LayoutOrder = 2,
				ZIndex = 25,
				OnChange = function(val)
					draft.displayName = val:sub(1, Z100.Config.Limits.DisplayNameMax)
					refreshLivePreview()
				end,
			})

			local avRow = Instance.new("Frame", idCard)
			avRow.Size = UDim2.new(1, 0, 0, 32)
			avRow.BackgroundTransparency = 1
			avRow.LayoutOrder = 3
			avRow.ZIndex = 25

			local _, avBox = C.TextInput(avRow, {
				Size = UDim2.new(1, -66, 1, 0),
				Placeholder = "Image Asset ID or URL (blank = Roblox)...",
				Text = draft.customAvatar,
				ZIndex = 26,
				OnSubmit = function(val)
					draft.customAvatar = val:match("^%s*(.-)%s*$") or ""
					refreshLivePreview()
				end,
			})
			avBox.FocusLost:Connect(function()
				draft.customAvatar = avBox.Text:match("^%s*(.-)%s*$") or ""
				refreshLivePreview()
			end)

			C.Button(avRow, {
				Size = UDim2.new(0, 60, 1, 0),
				Position = UDim2.new(1, -60, 0, 0),
				Variant = "secondary",
				Text = "Reset",
				TextSize = 10,
				ZIndex = 26,
				OnClick = function()
					avBox.Text = ""
					draft.customAvatar = ""
					refreshLivePreview()
				end,
			})

			-- ============================================================= --
			-- 3. ACTIVE COSMETICS PICKER (OWNED VIP ITEMS ONLY)
			-- ============================================================= --
			local cosCard = C.Card(scroll, { Name = "EditorCosmeticsCard", LayoutOrder = 3, ZIndex = 24 })
			C.SectionHeader(cosCard, "Active VIP Cosmetics", "Switch owned Decorations & Themes", 1, "Store >", function()
				Z100.Router.OpenStore("Decorations")
			end)

			local ownedDecors = { { id = "none", name = "None (Default)" } }
			for _, d in ipairs(Z100.Catalog.Decorations) do
				if Backend.OwnsDecoration(Z100.MyUid, d.id) then
					table.insert(ownedDecors, { id = d.id, name = d.name })
				end
			end

			local ownedThemes = { { id = "default_base", name = "Standard Obsidian" } }
			for _, t in ipairs(Z100.Catalog.ProfileThemes) do
				if Backend.OwnsTheme(Z100.MyUid, t.id) then
					table.insert(ownedThemes, { id = t.id, name = t.name })
				end
			end

			local decIdx = 1
			for i, item in ipairs(ownedDecors) do if item.id == draft.decoration then decIdx = i; break end end
			local decBtn
			decBtn = C.Button(cosCard, {
				Variant = "secondary",
				Text = "Decor (" .. tostring(#ownedDecors - 1) .. " Owned): " .. ownedDecors[decIdx].name .. " >",
				TextSize = 10,
				LayoutOrder = 2,
				ZIndex = 25,
				OnClick = function()
					if #ownedDecors <= 1 then
						Z100.UI.ShowToast("VIP Cosmetic", "VIP Decorations cost Rs.300 each (or Rs." .. tostring(Backend.GetBundlePrice()) .. " Bundle). Opening Store...", p.Gold)
						Z100.Router.OpenStore("Decorations")
						return
					end
					decIdx = (decIdx % #ownedDecors) + 1
					draft.decoration = ownedDecors[decIdx].id
					decBtn.Text = "Decor (" .. tostring(#ownedDecors - 1) .. " Owned): " .. ownedDecors[decIdx].name .. " >"
					refreshLivePreview()
				end,
			})

			local thmIdx = 1
			for i, item in ipairs(ownedThemes) do if item.id == draft.theme then thmIdx = i; break end end
			local thmBtn
			thmBtn = C.Button(cosCard, {
				Variant = "secondary",
				Text = "Theme (" .. tostring(#ownedThemes - 1) .. " Owned): " .. ownedThemes[thmIdx].name .. " >",
				TextSize = 10,
				LayoutOrder = 3,
				ZIndex = 25,
				OnClick = function()
					if #ownedThemes <= 1 then
						Z100.UI.ShowToast("VIP Theme", "Profile Themes cost Rs.300 each (or Rs." .. tostring(Backend.GetBundlePrice()) .. " Bundle). Opening Store...", p.Gold)
						Z100.Router.OpenStore("Themes")
						return
					end
					thmIdx = (thmIdx % #ownedThemes) + 1
					draft.theme = ownedThemes[thmIdx].id
					thmBtn.Text = "Theme (" .. tostring(#ownedThemes - 1) .. " Owned): " .. ownedThemes[thmIdx].name .. " >"
					refreshLivePreview()
				end,
			})

			-- ============================================================= --
			-- 4. PRIVACY & STORY VISIBILITY SETTINGS
			-- ============================================================= --
			local privCard = C.Card(scroll, { Name = "EditorPrivacyCard", LayoutOrder = 4, ZIndex = 24 })
			C.SectionHeader(privCard, "Privacy & Story Controls", "Manage followers, DMs & story audience", 1)

			C.ToggleRow(privCard, "Private Account", "Require approval for new followers", draft.privacy.isPrivate, 2, function(v)
				draft.privacy.isPrivate = v
			end)
			C.ToggleRow(privCard, "Allow New Followers", "Let other users follow your profile", draft.privacy.allowFollows, 3, function(v)
				draft.privacy.allowFollows = v
			end)
			C.ToggleRow(privCard, "Hide Followers & Following Lists", "Prevent others from opening your lists", draft.privacy.hideLists, 4, function(v)
				draft.privacy.hideLists = v
			end)

			local storyModes = { "Public", "Followers", "Private" }
			local sIdx = 1
			for i, v in ipairs(storyModes) do if v == draft.privacy.storyPrivacy then sIdx = i; break end end
			local stPrivBtn
			stPrivBtn = C.Button(privCard, {
				Variant = "ghost",
				Text = "Default Story Privacy: " .. draft.privacy.storyPrivacy .. " (Tap)",
				TextSize = 10,
				LayoutOrder = 5,
				ZIndex = 25,
				OnClick = function()
					sIdx = (sIdx % #storyModes) + 1
					draft.privacy.storyPrivacy = storyModes[sIdx]
					stPrivBtn.Text = "Default Story Privacy: " .. draft.privacy.storyPrivacy .. " (Tap)"
				end,
			})

			local dmModes = { "Everyone", "Followers", "Mutuals", "None" }
			local dIdx = 1
			for i, v in ipairs(dmModes) do if v == draft.privacy.dmPermission then dIdx = i; break end end
			local dmPrivBtn
			dmPrivBtn = C.Button(privCard, {
				Variant = "ghost",
				Text = "Who Can Message Me: " .. draft.privacy.dmPermission .. " (Tap)",
				TextSize = 10,
				LayoutOrder = 6,
				ZIndex = 25,
				OnClick = function()
					dIdx = (dIdx % #dmModes) + 1
					draft.privacy.dmPermission = dmModes[dIdx]
					dmPrivBtn.Text = "Who Can Message Me: " .. draft.privacy.dmPermission .. " (Tap)"
				end,
			})

			-- ============================================================= --
			-- 5. BLOCKED USERS MANAGER
			-- ============================================================= --
			local blkCard = C.Card(scroll, { Name = "EditorBlockedUsers", LayoutOrder = 5, ZIndex = 24 })
			C.SectionHeader(blkCard, "Blocked Users", "Unblock accounts anytime", 1)

			local blkCount = 0
			for bUid, val in pairs(blocks) do
				if val ~= nil and val ~= false then
					blkCount = blkCount + 1
					local acc = Util.GetAccountByUid(bUid)
					local row = Instance.new("Frame", blkCard)
					row.Size = UDim2.new(1, 0, 0, 34)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = blkCount + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local lbl = Instance.new("TextLabel", row)
					lbl.Size = UDim2.new(1, -84, 1, 0)
					lbl.Position = UDim2.new(0, 8, 0, 0)
					lbl.BackgroundTransparency = 1
					lbl.Font = Z100.Theme.Tokens.Fonts.Body
					lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary
					lbl.TextXAlignment = Enum.TextXAlignment.Left
					lbl.ClipsDescendants = true
					lbl.Text = "@" .. acc.Username .. " (UID: " .. tostring(bUid) .. ")"
					lbl.ZIndex = 26

					C.Button(row, {
						Size = UDim2.new(0, 68, 0, 24),
						Position = UDim2.new(1, -74, 0.5, -12),
						Variant = "secondary",
						Text = "Unblock",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								Backend.UnblockUser(bUid)
								Z100.Router.Navigate("ProfileEditor")
							end)
						end,
					})
				end
			end
			if blkCount == 0 then
				local none = Instance.new("TextLabel", blkCard)
				none.Size = UDim2.new(1, 0, 0, 20)
				none.BackgroundTransparency = 1
				none.Font = Z100.Theme.Tokens.Fonts.Body
				none.TextSize = 10
				none.TextColor3 = p.TextMuted
				none.TextXAlignment = Enum.TextXAlignment.Left
				none.Text = "You have not blocked any users."
				none.LayoutOrder = 2
				none.ZIndex = 25
			end

			-- ============================================================= --
			-- 6. SAVE & CANCEL FOOTER
			-- ============================================================= --
			local footer = Instance.new("Frame", scroll)
			footer.Size = UDim2.new(1, 0, 0, 34)
			footer.BackgroundTransparency = 1
			footer.LayoutOrder = 6
			footer.ZIndex = 25

			local saveBusy = false
			local saveBtn
			saveBtn = C.Button(footer, {
				Size = UDim2.new(0.54, -3, 1, 0),
				Variant = "success",
				Text = "Save Changes",
				TextSize = 11,
				ZIndex = 26,
				OnClick = function()
					if saveBusy then return end
					saveBusy = true
					saveBtn.Text = "Saving..."
					task.spawn(function()
						local ok, msg = Backend.SaveMyProfile(draft)
						saveBusy = false
						if ok then
							Z100.UI.ShowToast("Profile Saved", msg, p.Success, Z100.MyUid)
							Z100.Router.OpenProfile(Z100.MyUid)
						else
							if saveBtn and saveBtn.Parent then saveBtn.Text = "Save Changes" end
							Z100.UI.ShowToast("Save Failed", tostring(msg), p.Danger, Z100.MyUid)
						end
					end)
				end,
			})

			C.Button(footer, {
				Size = UDim2.new(0.46, -3, 1, 0),
				Position = UDim2.new(0.54, 3, 0, 0),
				Variant = "secondary",
				Text = "Cancel",
				TextSize = 11,
				ZIndex = 26,
				OnClick = function()
					Z100.Router.OpenProfile(Z100.MyUid)
				end,
			})
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 10 / 15 : COMPACT 400x380 PROFILE EDITOR SCREEN (LIVE PREVIEW & PRIVACY)
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend

	local editorRenderSeq = 0

	function Z100.Screens.RenderProfileEditor(host)
		if not host or not host.Parent then return end

		editorRenderSeq = editorRenderSeq + 1
		local mySeq = editorRenderSeq
		local p = Z100.Theme.Get()

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_ProfileEditorScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local skel = C.LoadingSkeleton(scroll, 4, 56, 1)

		task.spawn(function()
			Backend.FetchEntitlements(Z100.MyUid, true)
			local prof = Backend.FetchProfile(Z100.MyUid, true)
			local blocks = Backend.FetchMyBlocks()

			if editorRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			if not prof then
				C.ErrorState(scroll, "Failed to load your profile data for editing.", function()
					Z100.Router.Navigate("ProfileEditor")
				end, 1)
				return
			end

			if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "EDIT PROFILE" end
			if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Identity, VIP cosmetics & privacy" end

			local draft = {
				displayName = prof.displayName or Z100.Player.DisplayName,
				customAvatar = prof.customAvatar or "",
				theme = prof.theme or "default_base",
				decoration = prof.decoration or "none",
				privacy = {
					isPrivate = prof.privacy and prof.privacy.isPrivate == true,
					allowFollows = not (prof.privacy and prof.privacy.allowFollows == false),
					hideLists = prof.privacy and prof.privacy.hideLists == true,
					dmPermission = (prof.privacy and prof.privacy.dmPermission) or "Everyone",
					storyPrivacy = (prof.privacy and prof.privacy.storyPrivacy) or "Public",
				},
			}

			-- ============================================================= --
			-- 1. LIVE ANIMATED APPEARANCE PREVIEW PANEL (400px Compact Fit)
			-- ============================================================= --
			local previewCard = Instance.new("Frame", scroll)
			previewCard.Name = "EditorLivePreview"
			previewCard.Size = UDim2.new(1, 0, 0, 86)
			previewCard.BackgroundColor3 = p.Card
			previewCard.BorderSizePixel = 0
			previewCard.ClipsDescendants = true
			previewCard.LayoutOrder = 1
			previewCard.ZIndex = 24
			C.Corner(previewCard, Z100.Theme.Tokens.Radius.MD)

			local pvGrad = Instance.new("UIGradient", previewCard)
			pvGrad.Rotation = 135

			local pvAvWrap = Instance.new("Frame", previewCard)
			pvAvWrap.Size = UDim2.new(0, 52, 0, 52)
			pvAvWrap.Position = UDim2.new(0, 12, 0.5, -26)
			pvAvWrap.BackgroundColor3 = p.BgRoot
			pvAvWrap.ZIndex = 28
			C.Corner(pvAvWrap, Z100.Theme.Tokens.Radius.Pill)

			local pvImg = Instance.new("ImageLabel", pvAvWrap)
			pvImg.Size = UDim2.new(1, -4, 1, -4)
			pvImg.Position = UDim2.new(0.5, 0, 0.5, 0)
			pvImg.AnchorPoint = Vector2.new(0.5, 0.5)
			pvImg.BackgroundTransparency = 1
			pvImg.ScaleType = Enum.ScaleType.Crop
			pvImg.ZIndex = 29
			C.Corner(pvImg, Z100.Theme.Tokens.Radius.Pill)

			local pvName = Instance.new("TextLabel", previewCard)
			pvName.Size = UDim2.new(1, -86, 0, 20)
			pvName.Position = UDim2.new(0, 76, 0, 14)
			pvName.BackgroundTransparency = 1
			pvName.Font = Z100.Theme.Tokens.Fonts.Heading
			pvName.TextSize = 14
			pvName.TextXAlignment = Enum.TextXAlignment.Left
			pvName.ClipsDescendants = true
			pvName.ZIndex = 28

			local pvMeta = Instance.new("TextLabel", previewCard)
			pvMeta.Size = UDim2.new(1, -86, 0, 34)
			pvMeta.Position = UDim2.new(0, 76, 0, 36)
			pvMeta.BackgroundTransparency = 1
			pvMeta.Font = Z100.Theme.Tokens.Fonts.Body
			pvMeta.TextSize = 9
			pvMeta.TextXAlignment = Enum.TextXAlignment.Left
			pvMeta.TextWrapped = true
			pvMeta.ClipsDescendants = true
			pvMeta.ZIndex = 28

			local function refreshLivePreview()
				local tObj = Z100.Catalog.ResolveProfileTheme(draft.theme)
				local dObj = Z100.Catalog.DecorationMap[draft.decoration]
				previewCard.BackgroundColor3 = tObj.bg1
				pvGrad.Color = ColorSequence.new(tObj.bg1, tObj.bg2)
				Z100.Anim.ApplyFullProfileEffects(previewCard, pvGrad, tObj, tObj.id ~= "default_base")
				Util.LoadAvatarHeadshot(pvImg, Z100.MyUid, draft.customAvatar)
				Z100.Anim.ApplyAvatarDecoration(pvAvWrap, draft.decoration, false)

				pvName.Text = (draft.displayName ~= "" and draft.displayName) or Z100.Player.DisplayName
				if tObj.id ~= "default_base" then
					Z100.Anim.ApplyGradientText(pvName, tObj.accent, tObj.accent2)
				else
					local oldG = pvName:FindFirstChild("V100TextGrad")
					if oldG then oldG:Destroy() end
					pvName.TextColor3 = tObj.textColor
				end

				pvMeta.TextColor3 = tObj.subText
				pvMeta.Text = string.format(
					"@%s (Roblox Identity Locked)\nDecor: %s | Theme: %s",
					Z100.MyName,
					dObj and dObj.name or "None",
					tObj.name
				)
			end
			refreshLivePreview()

			-- ============================================================= --
			-- 2. IDENTITY & PROFILE IMAGE SECTION
			-- ============================================================= --
			local idCard = C.Card(scroll, { Name = "EditorIdentityCard", LayoutOrder = 2, ZIndex = 24 })
			C.SectionHeader(idCard, "Identity & Profile Picture", "Display name & avatar asset", 1)

			C.TextInput(idCard, {
				Placeholder = "Display Name (max " .. tostring(Z100.Config.Limits.DisplayNameMax) .. " chars)...",
				Text = draft.displayName,
				LayoutOrder = 2,
				ZIndex = 25,
				OnChange = function(val)
					draft.displayName = val:sub(1, Z100.Config.Limits.DisplayNameMax)
					refreshLivePreview()
				end,
			})

			local avRow = Instance.new("Frame", idCard)
			avRow.Size = UDim2.new(1, 0, 0, 32)
			avRow.BackgroundTransparency = 1
			avRow.LayoutOrder = 3
			avRow.ZIndex = 25

			local _, avBox = C.TextInput(avRow, {
				Size = UDim2.new(1, -66, 1, 0),
				Placeholder = "Image Asset ID or URL (blank = Roblox)...",
				Text = draft.customAvatar,
				ZIndex = 26,
				OnSubmit = function(val)
					draft.customAvatar = val:match("^%s*(.-)%s*$") or ""
					refreshLivePreview()
				end,
			})
			avBox.FocusLost:Connect(function()
				draft.customAvatar = avBox.Text:match("^%s*(.-)%s*$") or ""
				refreshLivePreview()
			end)

			C.Button(avRow, {
				Size = UDim2.new(0, 60, 1, 0),
				Position = UDim2.new(1, -60, 0, 0),
				Variant = "secondary",
				Text = "Reset",
				TextSize = 10,
				ZIndex = 26,
				OnClick = function()
					avBox.Text = ""
					draft.customAvatar = ""
					refreshLivePreview()
				end,
			})

			-- ============================================================= --
			-- 3. ACTIVE COSMETICS PICKER (OWNED VIP ITEMS ONLY)
			-- ============================================================= --
			local cosCard = C.Card(scroll, { Name = "EditorCosmeticsCard", LayoutOrder = 3, ZIndex = 24 })
			C.SectionHeader(cosCard, "Active VIP Cosmetics", "Switch owned Decorations & Themes", 1, "Store >", function()
				Z100.Router.OpenStore("Decorations")
			end)

			local ownedDecors = { { id = "none", name = "None (Default)" } }
			for _, d in ipairs(Z100.Catalog.Decorations) do
				if Backend.OwnsDecoration(Z100.MyUid, d.id) then
					table.insert(ownedDecors, { id = d.id, name = d.name })
				end
			end

			local ownedThemes = { { id = "default_base", name = "Standard Obsidian" } }
			for _, t in ipairs(Z100.Catalog.ProfileThemes) do
				if Backend.OwnsTheme(Z100.MyUid, t.id) then
					table.insert(ownedThemes, { id = t.id, name = t.name })
				end
			end

			local decIdx = 1
			for i, item in ipairs(ownedDecors) do if item.id == draft.decoration then decIdx = i; break end end
			local decBtn
			decBtn = C.Button(cosCard, {
				Variant = "secondary",
				Text = "Decor (" .. tostring(#ownedDecors - 1) .. " Owned): " .. ownedDecors[decIdx].name .. " >",
				TextSize = 10,
				LayoutOrder = 2,
				ZIndex = 25,
				OnClick = function()
					if #ownedDecors <= 1 then
						Z100.UI.ShowToast("VIP Cosmetic", "VIP Decorations cost Rs.300 each (or Rs." .. tostring(Backend.GetBundlePrice()) .. " Bundle). Opening Store...", p.Gold)
						Z100.Router.OpenStore("Decorations")
						return
					end
					decIdx = (decIdx % #ownedDecors) + 1
					draft.decoration = ownedDecors[decIdx].id
					decBtn.Text = "Decor (" .. tostring(#ownedDecors - 1) .. " Owned): " .. ownedDecors[decIdx].name .. " >"
					refreshLivePreview()
				end,
			})

			local thmIdx = 1
			for i, item in ipairs(ownedThemes) do if item.id == draft.theme then thmIdx = i; break end end
			local thmBtn
			thmBtn = C.Button(cosCard, {
				Variant = "secondary",
				Text = "Theme (" .. tostring(#ownedThemes - 1) .. " Owned): " .. ownedThemes[thmIdx].name .. " >",
				TextSize = 10,
				LayoutOrder = 3,
				ZIndex = 25,
				OnClick = function()
					if #ownedThemes <= 1 then
						Z100.UI.ShowToast("VIP Theme", "Profile Themes cost Rs.300 each (or Rs." .. tostring(Backend.GetBundlePrice()) .. " Bundle). Opening Store...", p.Gold)
						Z100.Router.OpenStore("Themes")
						return
					end
					thmIdx = (thmIdx % #ownedThemes) + 1
					draft.theme = ownedThemes[thmIdx].id
					thmBtn.Text = "Theme (" .. tostring(#ownedThemes - 1) .. " Owned): " .. ownedThemes[thmIdx].name .. " >"
					refreshLivePreview()
				end,
			})

			-- ============================================================= --
			-- 4. PRIVACY & STORY VISIBILITY SETTINGS
			-- ============================================================= --
			local privCard = C.Card(scroll, { Name = "EditorPrivacyCard", LayoutOrder = 4, ZIndex = 24 })
			C.SectionHeader(privCard, "Privacy & Story Controls", "Manage followers, DMs & story audience", 1)

			C.ToggleRow(privCard, "Private Account", "Require approval for new followers", draft.privacy.isPrivate, 2, function(v)
				draft.privacy.isPrivate = v
			end)
			C.ToggleRow(privCard, "Allow New Followers", "Let other users follow your profile", draft.privacy.allowFollows, 3, function(v)
				draft.privacy.allowFollows = v
			end)
			C.ToggleRow(privCard, "Hide Followers & Following Lists", "Prevent others from opening your lists", draft.privacy.hideLists, 4, function(v)
				draft.privacy.hideLists = v
			end)

			local storyModes = { "Public", "Followers", "Private" }
			local sIdx = 1
			for i, v in ipairs(storyModes) do if v == draft.privacy.storyPrivacy then sIdx = i; break end end
			local stPrivBtn
			stPrivBtn = C.Button(privCard, {
				Variant = "ghost",
				Text = "Default Story Privacy: " .. draft.privacy.storyPrivacy .. " (Tap)",
				TextSize = 10,
				LayoutOrder = 5,
				ZIndex = 25,
				OnClick = function()
					sIdx = (sIdx % #storyModes) + 1
					draft.privacy.storyPrivacy = storyModes[sIdx]
					stPrivBtn.Text = "Default Story Privacy: " .. draft.privacy.storyPrivacy .. " (Tap)"
				end,
			})

			local dmModes = { "Everyone", "Followers", "Mutuals", "None" }
			local dIdx = 1
			for i, v in ipairs(dmModes) do if v == draft.privacy.dmPermission then dIdx = i; break end end
			local dmPrivBtn
			dmPrivBtn = C.Button(privCard, {
				Variant = "ghost",
				Text = "Who Can Message Me: " .. draft.privacy.dmPermission .. " (Tap)",
				TextSize = 10,
				LayoutOrder = 6,
				ZIndex = 25,
				OnClick = function()
					dIdx = (dIdx % #dmModes) + 1
					draft.privacy.dmPermission = dmModes[dIdx]
					dmPrivBtn.Text = "Who Can Message Me: " .. draft.privacy.dmPermission .. " (Tap)"
				end,
			})

			-- ============================================================= --
			-- 5. BLOCKED USERS MANAGER
			-- ============================================================= --
			local blkCard = C.Card(scroll, { Name = "EditorBlockedUsers", LayoutOrder = 5, ZIndex = 24 })
			C.SectionHeader(blkCard, "Blocked Users", "Unblock accounts anytime", 1)

			local blkCount = 0
			for bUid, val in pairs(blocks) do
				if val ~= nil and val ~= false then
					blkCount = blkCount + 1
					local acc = Util.GetAccountByUid(bUid)
					local row = Instance.new("Frame", blkCard)
					row.Size = UDim2.new(1, 0, 0, 34)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = blkCount + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local lbl = Instance.new("TextLabel", row)
					lbl.Size = UDim2.new(1, -84, 1, 0)
					lbl.Position = UDim2.new(0, 8, 0, 0)
					lbl.BackgroundTransparency = 1
					lbl.Font = Z100.Theme.Tokens.Fonts.Body
					lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary
					lbl.TextXAlignment = Enum.TextXAlignment.Left
					lbl.ClipsDescendants = true
					lbl.Text = "@" .. acc.Username .. " (UID: " .. tostring(bUid) .. ")"
					lbl.ZIndex = 26

					C.Button(row, {
						Size = UDim2.new(0, 68, 0, 24),
						Position = UDim2.new(1, -74, 0.5, -12),
						Variant = "secondary",
						Text = "Unblock",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								Backend.UnblockUser(bUid)
								Z100.Router.Navigate("ProfileEditor")
							end)
						end,
					})
				end
			end
			if blkCount == 0 then
				local none = Instance.new("TextLabel", blkCard)
				none.Size = UDim2.new(1, 0, 0, 20)
				none.BackgroundTransparency = 1
				none.Font = Z100.Theme.Tokens.Fonts.Body
				none.TextSize = 10
				none.TextColor3 = p.TextMuted
				none.TextXAlignment = Enum.TextXAlignment.Left
				none.Text = "You have not blocked any users."
				none.LayoutOrder = 2
				none.ZIndex = 25
			end

			-- ============================================================= --
			-- 6. SAVE & CANCEL FOOTER
			-- ============================================================= --
			local footer = Instance.new("Frame", scroll)
			footer.Size = UDim2.new(1, 0, 0, 34)
			footer.BackgroundTransparency = 1
			footer.LayoutOrder = 6
			footer.ZIndex = 25

			local saveBusy = false
			local saveBtn
			saveBtn = C.Button(footer, {
				Size = UDim2.new(0.54, -3, 1, 0),
				Variant = "success",
				Text = "Save Changes",
				TextSize = 11,
				ZIndex = 26,
				OnClick = function()
					if saveBusy then return end
					saveBusy = true
					saveBtn.Text = "Saving..."
					task.spawn(function()
						local ok, msg = Backend.SaveMyProfile(draft)
						saveBusy = false
						if ok then
							Z100.UI.ShowToast("Profile Saved", msg, p.Success, Z100.MyUid)
							Z100.Router.OpenProfile(Z100.MyUid)
						else
							if saveBtn and saveBtn.Parent then saveBtn.Text = "Save Changes" end
							Z100.UI.ShowToast("Save Failed", tostring(msg), p.Danger, Z100.MyUid)
						end
					end)
				end,
			})

			C.Button(footer, {
				Size = UDim2.new(0.46, -3, 1, 0),
				Position = UDim2.new(0.54, 3, 0, 0),
				Variant = "secondary",
				Text = "Cancel",
				TextSize = 11,
				ZIndex = 26,
				OnClick = function()
					Z100.Router.OpenProfile(Z100.MyUid)
				end,
			})
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 11 / 15 : STORIES FEED, FREE STORY MUSIC EDITOR & STORY VIEWER
-- ========================================================================= --

do
	local Lighting = Z100.Services.Lighting
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend

	local storiesFeedSeq = 0
	local storyEditorSeq = 0
	local viewerSessionSeq = 0

	-- ===================================================================== --
	-- [SECTION A : COMPACT 400x380 STORIES FEED & MY ACTIVE STORIES]
	-- ===================================================================== --
	function Z100.Screens.RenderStories(host)
		if not host or not host.Parent then return end

		storiesFeedSeq = storiesFeedSeq + 1
		local mySeq = storiesFeedSeq
		local p = Z100.Theme.Get()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "STORIES" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "24-hour photo & free music stories" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_StoriesScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 24)

		-- Top Action Row
		local topRow = Instance.new("Frame", scroll)
		topRow.Size = UDim2.new(1, 0, 0, 32)
		topRow.BackgroundTransparency = 1
		topRow.LayoutOrder = 1
		topRow.ZIndex = 24

		C.Button(topRow, {
			Size = UDim2.new(0.70, -3, 1, 0),
			Variant = "primary",
			Text = "+ Create Photo Story (24h)",
			TextSize = 10,
			ZIndex = 25,
			OnClick = function() Z100.Router.Navigate("StoryEditor") end,
		})

		C.Button(topRow, {
			Size = UDim2.new(0.30, -2, 1, 0),
			Position = UDim2.new(0.70, 3, 0, 0),
			Variant = "secondary",
			Text = "Refresh",
			TextSize = 10,
			ZIndex = 25,
			OnClick = function() Z100.Router.Navigate("Stories") end,
		})

		local skel = C.LoadingSkeleton(scroll, 3, 60, 2)

		task.spawn(function()
			local buckets, myStories = Backend.FetchStoriesFeed()

			if storiesFeedSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			-- 1. Active Stories Ring Tray
			local trayCard = C.Card(scroll, {
				Name = "StoriesActiveTray",
				LayoutOrder = 2,
				PadY = 8,
				PadX = 10,
				ListGap = 5,
				ZIndex = 24,
			})

			C.SectionHeader(trayCard, "Active Stories (" .. tostring(#buckets) .. ")", "Tap any glowing ring to watch", 1)

			if #buckets == 0 then
				C.EmptyState(trayCard, "24H", "No Active Stories", "Be the first to share a 24h photo & music story!", "+ Create Story", function()
					Z100.Router.Navigate("StoryEditor")
				end, 2)
			else
				local hScroll = Instance.new("ScrollingFrame", trayCard)
				hScroll.Size = UDim2.new(1, 0, 0, 72)
				hScroll.BackgroundTransparency = 1
				hScroll.ScrollBarThickness = 2
				hScroll.ScrollBarImageColor3 = p.Accent
				hScroll.ScrollingDirection = Enum.ScrollingDirection.X
				hScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
				hScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
				hScroll.LayoutOrder = 2
				hScroll.ZIndex = 25
				C.ListLayout(hScroll, 8, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)
				C.Padding(hScroll, 2, 4, 2, 4)

				for idx, bucket in ipairs(buckets) do
					local acc = Util.GetAccountByUid(bucket.uid)
					local prof = State.Profiles[bucket.uid]

					local item = Instance.new("TextButton", hScroll)
					item.Size = UDim2.new(0, 58, 0, 66)
					item.BackgroundTransparency = 1
					item.Text = ""
					item.LayoutOrder = idx
					item.ZIndex = 26

					local avHold = Instance.new("Frame", item)
					avHold.Size = UDim2.new(0, 44, 0, 44)
					avHold.Position = UDim2.new(0.5, -22, 0, 3)
					avHold.BackgroundColor3 = p.BgRoot
					avHold.ZIndex = 27
					C.Corner(avHold, Z100.Theme.Tokens.Radius.Pill)

					local img = Instance.new("ImageLabel", avHold)
					img.Size = UDim2.new(1, -4, 1, -4)
					img.Position = UDim2.new(0.5, 0, 0.5, 0)
					img.AnchorPoint = Vector2.new(0.5, 0.5)
					img.BackgroundTransparency = 1
					img.ScaleType = Enum.ScaleType.Crop
					img.ZIndex = 28
					C.Corner(img, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(img, bucket.uid, prof and prof.customAvatar)
					Z100.Anim.ApplyStoryRing(avHold, bucket.ring)

					local uLbl = Instance.new("TextLabel", item)
					uLbl.Size = UDim2.new(1, 0, 0, 13)
					uLbl.Position = UDim2.new(0, 0, 1, -14)
					uLbl.BackgroundTransparency = 1
					uLbl.Font = Z100.Theme.Tokens.Fonts.Title
					uLbl.TextSize = 9
					uLbl.TextColor3 = p.TextPrimary
					uLbl.ClipsDescendants = true
					uLbl.Text = (bucket.uid == Z100.MyUid) and "Your Story" or acc.DisplayName
					uLbl.ZIndex = 27

					item.MouseButton1Click:Connect(function()
						Z100.Stories.OpenViewer(bucket.uid, bucket.stories, 1)
					end)
				end
			end

			-- 2. My Active Stories Manager
			local myCard = C.Card(scroll, {
				Name = "MyActiveStoriesCard",
				LayoutOrder = 3,
				ZIndex = 24,
			})

			C.SectionHeader(myCard, "My Active Stories (" .. tostring(#myStories) .. ")", "Auto-expire after 24 hours", 1)

			if #myStories == 0 then
				local em = Instance.new("TextLabel", myCard)
				em.Size = UDim2.new(1, 0, 0, 22)
				em.BackgroundTransparency = 1
				em.Font = Z100.Theme.Tokens.Fonts.Body
				em.TextSize = 10
				em.TextColor3 = p.TextMuted
				em.TextXAlignment = Enum.TextXAlignment.Left
				em.Text = "You have no active stories in the last 24 hours."
				em.LayoutOrder = 2
				em.ZIndex = 25
			else
				for idx, st in ipairs(myStories) do
					local row = Instance.new("Frame", myCard)
					row.Size = UDim2.new(1, 0, 0, 50)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = idx + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local thumb = Instance.new("ImageLabel", row)
					thumb.Size = UDim2.new(0, 38, 0, 38)
					thumb.Position = UDim2.new(0, 6, 0.5, -19)
					thumb.BackgroundColor3 = p.BgRoot
					thumb.ScaleType = Enum.ScaleType.Crop
					thumb.ZIndex = 26
					C.Corner(thumb, Z100.Theme.Tokens.Radius.XS)
					Util.LoadImageSafe(thumb, st.imageRef)

					local info = Instance.new("TextLabel", row)
					info.Size = UDim2.new(1, -142, 1, -6)
					info.Position = UDim2.new(0, 50, 0, 3)
					info.BackgroundTransparency = 1
					info.Font = Z100.Theme.Tokens.Fonts.Body
					info.TextSize = 10
					info.TextColor3 = p.TextPrimary
					info.TextXAlignment = Enum.TextXAlignment.Left
					info.TextWrapped = true
					info.ClipsDescendants = true
					info.RichText = true
					info.ZIndex = 26
					local cap = (st.caption and st.caption ~= "") and st.caption:sub(1, 24) or "Photo Story"
					local musTag = (type(st.music) == "table" and st.music.title) and (" | MP3: " .. tostring(st.music.title):sub(1, 14)) or ""
					info.Text = "<b>" .. Util.EscapeRichText(cap) .. "</b>\n"
						.. Util.RichFont(tostring(st.privacy or "Public") .. " | " .. Util.TimeAgo(st.createdAt) .. musTag, p.TextSecondary, 9)

					C.Button(row, {
						Size = UDim2.new(0, 48, 0, 26),
						Position = UDim2.new(1, -88, 0.5, -13),
						Variant = "primary",
						Text = "View",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function() Z100.Stories.OpenViewer(Z100.MyUid, myStories, idx) end,
					})

					C.Button(row, {
						Size = UDim2.new(0, 32, 0, 26),
						Position = UDim2.new(1, -36, 0.5, -13),
						Variant = "danger",
						Text = "DEL",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function()
							C.ConfirmDialog("Delete Story", "Permanently delete this active story?", "Delete", "danger", function()
								local ok, msg = Backend.DeleteStory(Z100.MyUid, st.id)
								Z100.UI.ShowToast(ok and "Deleted" or "Error", msg, p.Danger)
								Z100.Router.Navigate("Stories")
							end)
						end,
					})
				end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION B : COMPACT STORY CREATION EDITOR (100% FREE STORY MUSIC)]
	-- ===================================================================== --
	function Z100.Screens.RenderStoryEditor(host)
		if not host or not host.Parent then return end

		storyEditorSeq = storyEditorSeq + 1
		Z100.Music.StopAudio("ZaynV100_StoryAudio")
		local p = Z100.Theme.Get()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "CREATE STORY" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Design your 24h photo & free music story" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_StoryEditorScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local prof = State.Profiles[Z100.MyUid]
		local defaultPriv = (prof and prof.privacy and prof.privacy.storyPrivacy) or "Public"

		local draft = {
			imageRef = "",
			caption = "",
			overlayText = "",
			sticker = "",
			bgHex = "obsidian",
			privacy = defaultPriv,
			music = Z100.Stories.DraftMusic,
		}

		-- 1. LIVE STORY PREVIEW CANVAS
		local pvCard = C.Card(scroll, {
			Name = "StoryLivePreviewWrap",
			LayoutOrder = 1,
			FixedHeight = true,
			Size = UDim2.new(1, 0, 0, 188),
			StrokeColor = p.BorderGlow,
			Padding = false,
			UseList = false,
			ZIndex = 24,
		})

		local canvas = Instance.new("Frame", pvCard)
		canvas.Size = UDim2.new(0, 128, 0, 174)
		canvas.Position = UDim2.new(0.5, 0, 0.5, 0)
		canvas.AnchorPoint = Vector2.new(0.5, 0.5)
		canvas.BackgroundColor3 = Z100.Stories.Backgrounds[1].c1
		canvas.ClipsDescendants = true
		canvas.ZIndex = 25
		C.Corner(canvas, Z100.Theme.Tokens.Radius.SM)

		local pvGrad = Instance.new("UIGradient", canvas)
		pvGrad.Rotation = 135
		pvGrad.Color = ColorSequence.new(Z100.Stories.Backgrounds[1].c1, Z100.Stories.Backgrounds[1].c2)

		local pvImg = Instance.new("ImageLabel", canvas)
		pvImg.Size = UDim2.new(1, 0, 1, 0)
		pvImg.BackgroundTransparency = 1
		pvImg.ScaleType = Enum.ScaleType.Crop
		pvImg.Image = ""
		pvImg.ZIndex = 26

		local pvHint = Instance.new("TextLabel", canvas)
		pvHint.Size = UDim2.new(1, -12, 0, 44)
		pvHint.Position = UDim2.new(0, 6, 0.5, -22)
		pvHint.BackgroundTransparency = 1
		pvHint.Font = Z100.Theme.Tokens.Fonts.Title
		pvHint.TextSize = 9
		pvHint.TextColor3 = p.TextSecondary
		pvHint.TextWrapped = true
		pvHint.Text = "Live Preview\nPaste Asset ID or URL"
		pvHint.ZIndex = 27

		local pvSticker = Instance.new("TextLabel", canvas)
		pvSticker.Size = UDim2.new(0, 44, 0, 22)
		pvSticker.Position = UDim2.new(1, -48, 0, 28)
		pvSticker.BackgroundColor3 = p.Accent
		pvSticker.BackgroundTransparency = 0.2
		pvSticker.Font = Z100.Theme.Tokens.Fonts.Heading
		pvSticker.TextSize = 10
		pvSticker.TextColor3 = Color3.fromRGB(255, 255, 255)
		pvSticker.Text = ""
		pvSticker.Visible = false
		pvSticker.ZIndex = 28
		C.Corner(pvSticker, Z100.Theme.Tokens.Radius.Pill)

		local pvOverlay = Instance.new("TextLabel", canvas)
		pvOverlay.Size = UDim2.new(1, -10, 0, 28)
		pvOverlay.Position = UDim2.new(0, 5, 0.46, -14)
		pvOverlay.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		pvOverlay.BackgroundTransparency = 1
		pvOverlay.Font = Z100.Theme.Tokens.Fonts.Heading
		pvOverlay.TextSize = 11
		pvOverlay.TextColor3 = Color3.fromRGB(255, 255, 255)
		pvOverlay.TextWrapped = true
		pvOverlay.Text = ""
		pvOverlay.ZIndex = 28
		C.Corner(pvOverlay, Z100.Theme.Tokens.Radius.XS)

		local pvMusicPill = Instance.new("TextLabel", canvas)
		pvMusicPill.Size = UDim2.new(1, -10, 0, 18)
		pvMusicPill.Position = UDim2.new(0, 5, 0, 6)
		pvMusicPill.BackgroundColor3 = Color3.fromRGB(10, 14, 24)
		pvMusicPill.BackgroundTransparency = 0.22
		pvMusicPill.Font = Z100.Theme.Tokens.Fonts.Title
		pvMusicPill.TextSize = 8
		pvMusicPill.TextColor3 = Color3.fromRGB(0, 240, 195)
		pvMusicPill.ClipsDescendants = true
		pvMusicPill.Visible = false
		pvMusicPill.ZIndex = 28
		C.Corner(pvMusicPill, Z100.Theme.Tokens.Radius.Pill)

		local pvCaption = Instance.new("TextLabel", canvas)
		pvCaption.Size = UDim2.new(1, -10, 0, 28)
		pvCaption.Position = UDim2.new(0, 5, 1, -32)
		pvCaption.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		pvCaption.BackgroundTransparency = 0.42
		pvCaption.Font = Z100.Theme.Tokens.Fonts.Body
		pvCaption.TextSize = 9
		pvCaption.TextColor3 = Color3.fromRGB(255, 255, 255)
		pvCaption.TextWrapped = true
		pvCaption.Visible = false
		pvCaption.ZIndex = 28
		C.Corner(pvCaption, Z100.Theme.Tokens.Radius.XS)

		local function syncPreview()
			local bgObj = Z100.Stories.BackgroundMap[draft.bgHex] or Z100.Stories.Backgrounds[1]
			canvas.BackgroundColor3 = bgObj.c1
			pvGrad.Color = ColorSequence.new(bgObj.c1, bgObj.c2)

			if draft.imageRef ~= "" then
				pvHint.Visible = false
				Util.LoadImageSafe(pvImg, draft.imageRef)
			else
				pvImg.Image = ""
				pvHint.Visible = true
			end

			pvOverlay.Text = draft.overlayText
			pvOverlay.BackgroundTransparency = (draft.overlayText ~= "") and 0.45 or 1
			pvSticker.Text = draft.sticker
			pvSticker.Visible = (draft.sticker ~= "")
			pvCaption.Text = draft.caption
			pvCaption.Visible = (draft.caption ~= "")

			if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
				pvMusicPill.Visible = true
				pvMusicPill.Text = "MP3: " .. tostring(draft.music.title or "Track"):sub(1, 16)
			else
				pvMusicPill.Visible = false
			end
		end
		syncPreview()

		-- 2. EDITOR CONTROLS CARD
		local ctrl = C.Card(scroll, { Name = "StoryEditorControls", LayoutOrder = 2, ZIndex = 24 })

		C.TextInput(ctrl, {
			Placeholder = "Photo: Roblox Asset ID or image URL...",
			LayoutOrder = 1,
			ZIndex = 25,
			OnChange = function(v)
				draft.imageRef = v:gsub("^%s+", ""):gsub("%s+$", "")
				syncPreview()
			end,
		})

		C.TextInput(ctrl, {
			Placeholder = "Caption (optional, max 160 chars)...",
			LayoutOrder = 2,
			ZIndex = 25,
			OnChange = function(v)
				draft.caption = v:sub(1, Z100.Config.Limits.StoryCaptionMax)
				syncPreview()
			end,
		})

		C.TextInput(ctrl, {
			Placeholder = "Center Text Overlay (optional, max 80 chars)...",
			LayoutOrder = 3,
			ZIndex = 25,
			OnChange = function(v)
				draft.overlayText = v:sub(1, Z100.Config.Limits.StoryOverlayMax)
				syncPreview()
			end,
		})

		-- Stickers Strip (100% Roblox-safe tags)
		local stkScroll = Instance.new("ScrollingFrame", ctrl)
		stkScroll.Size = UDim2.new(1, 0, 0, 30)
		stkScroll.BackgroundTransparency = 1
		stkScroll.ScrollBarThickness = 0
		stkScroll.ScrollingDirection = Enum.ScrollingDirection.X
		stkScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
		stkScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
		stkScroll.LayoutOrder = 4
		stkScroll.ZIndex = 25
		C.ListLayout(stkScroll, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Left, Enum.VerticalAlignment.Center)

		for idx, em in ipairs(Z100.Stories.QuickStickers) do
			C.Button(stkScroll, {
				Size = UDim2.new(0, 40, 0, 26),
				Variant = "secondary",
				Text = em == "" and "Off" or em,
				TextSize = 9,
				LayoutOrder = idx,
				ZIndex = 26,
				OnClick = function()
					draft.sticker = em
					syncPreview()
				end,
			})
		end

		-- Background Swatches Row
		local bgRow = Instance.new("Frame", ctrl)
		bgRow.Size = UDim2.new(1, 0, 0, 26)
		bgRow.BackgroundTransparency = 1
		bgRow.LayoutOrder = 5
		bgRow.ZIndex = 25
		C.ListLayout(bgRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		for idx, bgObj in ipairs(Z100.Stories.Backgrounds) do
			local sw = Instance.new("TextButton", bgRow)
			sw.Size = UDim2.new(0.156, 0, 1, 0)
			sw.BackgroundColor3 = bgObj.c2
			sw.AutoButtonColor = false
			sw.Font = Z100.Theme.Tokens.Fonts.Title
			sw.TextSize = 8
			sw.TextColor3 = Color3.fromRGB(255, 255, 255)
			sw.Text = bgObj.name
			sw.LayoutOrder = idx
			sw.ZIndex = 26
			C.Corner(sw, Z100.Theme.Tokens.Radius.XS)
			local g = Instance.new("UIGradient", sw)
			g.Color = ColorSequence.new(bgObj.c1, bgObj.c2)
			sw.MouseButton1Click:Connect(function()
				draft.bgHex = bgObj.id
				syncPreview()
			end)
		end

		-- Online Music Attachment Box (100% FREE for all users!)
		local musicBox = C.Card(ctrl, {
			Name = "StoryMusicAttachment",
			LayoutOrder = 6,
			BackgroundColor3 = p.SurfaceElev,
			StrokeColor = Color3.fromRGB(0, 210, 175),
			PadY = 7,
			PadX = 8,
			ListGap = 5,
			ZIndex = 25,
		})

		local mLbl = Instance.new("TextLabel", musicBox)
		mLbl.Size = UDim2.new(1, 0, 0, 16)
		mLbl.BackgroundTransparency = 1
		mLbl.Font = Z100.Theme.Tokens.Fonts.Title
		mLbl.TextSize = 9
		mLbl.TextColor3 = Color3.fromRGB(0, 238, 195)
		mLbl.TextXAlignment = Enum.TextXAlignment.Left
		mLbl.ClipsDescendants = true
		mLbl.LayoutOrder = 1
		mLbl.ZIndex = 26

		local function updateMusicLbl()
			if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
				mLbl.Text = string.format("MP3: %s (Start:%ds | Vol:%d%%)",
					tostring(draft.music.title):sub(1, 18),
					math.floor(draft.music.startTime or 0),
					math.floor((draft.music.volume or 0.7) * 100))
			else
				mLbl.Text = "Story Music: None selected (FREE)"
			end
		end
		updateMusicLbl()

		local mBtnRow = Instance.new("Frame", musicBox)
		mBtnRow.Size = UDim2.new(1, 0, 0, 28)
		mBtnRow.BackgroundTransparency = 1
		mBtnRow.LayoutOrder = 2
		mBtnRow.ZIndex = 26
		C.ListLayout(mBtnRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		C.Button(mBtnRow, {
			Size = UDim2.new(0.32, -2, 1, 0),
			Variant = "success",
			Text = "Pick Song",
			TextSize = 9,
			LayoutOrder = 1,
			ZIndex = 27,
			OnClick = function()
				task.spawn(function()
					local tracks = Backend.FetchMyMusicLibrary(true)
					if #tracks == 0 then
						Z100.UI.ShowToast("My Music Empty", "Search & save a song in Free Music Studio first!", p.Info)
						Z100.Router.Navigate("MusicStudio")
						return
					end
					local modal = C.OpenModal({
						Name = "ZaynV100_TrackPicker",
						Title = "Select Song From My Music",
						Width = 340,
						FixedHeight = 260,
						AccentColor = Color3.fromRGB(0, 235, 195),
						UseList = false,
					})
					if not modal then return end
					local sc = Instance.new("ScrollingFrame", modal.Body)
					sc.Size = UDim2.new(1, 0, 1, 0)
					sc.BackgroundTransparency = 1
					sc.BorderSizePixel = 0
					sc.ScrollBarThickness = 2
					sc.ZIndex = modal.Body.ZIndex + 1
					local sl = C.ListLayout(sc, 5)
					C.AttachAutoCanvas(sc, sl, 8)

					for idx, tr in ipairs(tracks) do
						C.Button(sc, {
							Size = UDim2.new(1, -4, 0, 34),
							Variant = "secondary",
							Text = tostring(tr.title):sub(1, 24) .. " - " .. tostring(tr.artist or "YT"):sub(1, 14),
							TextSize = 9,
							LayoutOrder = idx,
							ZIndex = sc.ZIndex + 1,
							OnClick = function()
								draft.music = {
									videoId = tr.videoId,
									title = tr.title,
									artist = tr.artist,
									duration = tr.duration,
									thumbnail = tr.thumbnail,
									startTime = tr.startTime or 0,
									volume = tr.volume or 0.7,
								}
								Z100.Stories.SetDraftMusic(draft.music)
								updateMusicLbl()
								syncPreview()
								modal.Close()
							end,
						})
					end
				end)
			end,
		})

		C.Button(mBtnRow, {
			Size = UDim2.new(0.24, -2, 1, 0),
			Variant = "primary",
			Text = "Test",
			TextSize = 9,
			LayoutOrder = 2,
			ZIndex = 27,
			OnClick = function()
				if type(draft.music) == "table" and tostring(draft.music.videoId or "") ~= "" then
					Z100.Music.PlayOnlineTrack(draft.music, "ZaynV100_StoryAudio", function(st, detail)
						if not mLbl or not mLbl.Parent then return end
						if st == "loading" then mLbl.Text = tostring(detail)
						elseif st == "error" then mLbl.Text = "Err: " .. tostring(detail)
						elseif st == "playing" then mLbl.Text = "Playing: " .. tostring(draft.music.title):sub(1, 22) end
					end)
				else
					Z100.UI.ShowToast("No Song", "Select a saved song first.", p.TextMuted)
				end
			end,
		})

		C.Button(mBtnRow, {
			Size = UDim2.new(0.22, -2, 1, 0),
			Variant = "secondary",
			Text = "Vol",
			TextSize = 9,
			LayoutOrder = 3,
			ZIndex = 27,
			OnClick = function()
				if type(draft.music) ~= "table" then return end
				local vols = { 0.35, 0.7, 0.9, 1.0 }
				local cur = draft.music.volume or 0.7
				local nextV = vols[1]
				for idx, v in ipairs(vols) do
					if math.abs(v - cur) < 0.08 then nextV = vols[(idx % #vols) + 1]; break end
				end
				draft.music.volume = nextV
				updateMusicLbl()
			end,
		})

		C.Button(mBtnRow, {
			Size = UDim2.new(0.20, -2, 1, 0),
			Variant = "danger",
			Text = "Clear",
			TextSize = 9,
			LayoutOrder = 4,
			ZIndex = 27,
			OnClick = function()
				Z100.Music.StopAudio("ZaynV100_StoryAudio")
				draft.music = nil
				Z100.Stories.SetDraftMusic(nil)
				updateMusicLbl()
				syncPreview()
			end,
		})

		-- Privacy Selector + Publish Button
		local privModes = { "Public", "Followers", "Private" }
		local pIdx = 1
		for i, v in ipairs(privModes) do if v == draft.privacy then pIdx = i; break end end

		local privBtn
		privBtn = C.Button(ctrl, {
			Variant = "ghost",
			Text = "Story Privacy: " .. draft.privacy .. " (Tap)",
			TextSize = 10,
			LayoutOrder = 7,
			ZIndex = 25,
			OnClick = function()
				pIdx = (pIdx % #privModes) + 1
				draft.privacy = privModes[pIdx]
				privBtn.Text = "Story Privacy: " .. draft.privacy .. " (Tap)"
			end,
		})

		local pubBusy = false
		local pubBtn
		pubBtn = C.Button(ctrl, {
			Height = 36,
			Variant = "success",
			Text = "PUBLISH STORY (24H LIVE)",
			TextSize = 11,
			LayoutOrder = 8,
			ZIndex = 25,
			OnClick = function()
				if pubBusy then return end
				pubBusy = true
				pubBtn.Text = "Publishing..."
				Z100.Music.StopAudio("ZaynV100_StoryAudio")
				task.spawn(function()
					local ok, res = Backend.PublishStory(draft)
					pubBusy = false
					if ok then
						Z100.Stories.SetDraftMusic(nil)
						Z100.UI.ShowToast("Story Published!", "Your 24-hour photo story is now live!", p.Success, Z100.MyUid)
						Z100.Router.Navigate("Stories")
					else
						if pubBtn and pubBtn.Parent then pubBtn.Text = "PUBLISH STORY (24H LIVE)" end
						Z100.UI.ShowToast("Publish Failed", tostring(res), p.Danger)
					end
				end)
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION C : FULL-SCREEN INSTAGRAM STORY VIEWER (INSTANT AUDIO)]
	-- ===================================================================== --
	function Z100.Stories.CloseViewer()
		viewerSessionSeq = viewerSessionSeq + 1
		Z100.Music.StopAudio("ZaynV100_StoryAudio")
		if Z100.Stories._progressAnimId then
			Z100.Anim.Unregister(Z100.Stories._progressAnimId)
			Z100.Stories._progressAnimId = nil
		end
		if Lighting and Lighting:FindFirstChild("ZaynV100_Blur") then
			Lighting.ZaynV100_Blur:Destroy()
		end
		local old = Z100.UI.ScreenGui and Z100.UI.ScreenGui:FindFirstChild("ZaynV100_StoryViewer")
		if old then old:Destroy() end
	end

	function Z100.Stories.OpenViewer(ownerUid, storiesList, startIndex)
		if type(storiesList) ~= "table" or #storiesList == 0 then return end
		Z100.Stories.CloseViewer()

		local p = Z100.Theme.Get()
		local mySession = viewerSessionSeq
		local uidStr = tostring(ownerUid)
		local isOwner = (uidStr == Z100.MyUid)
		local canModerate = isOwner or Util.IsAdmin()
		local curIdx = math.clamp(tonumber(startIndex) or 1, 1, #storiesList)
		local paused = false
		local storyStartClock = os.clock()
		local STORY_DURATION = 8.0

		if Lighting and not State.Prefs.AntiLagMode then
			local blur = Instance.new("BlurEffect", Lighting)
			blur.Name = "ZaynV100_Blur"
			blur.Size = 14
		end

		local overlay = Instance.new("Frame", Z100.UI.ScreenGui)
		overlay.Name = "ZaynV100_StoryViewer"
		overlay.Size = UDim2.new(1, 0, 1, 0)
		overlay.BackgroundColor3 = Color3.fromRGB(4, 4, 8)
		overlay.BackgroundTransparency = 0.18
		overlay.Active = true
		overlay.ZIndex = 1600

		local vp = Z100.UI.GetViewportSize()
		local cardH = math.clamp(math.floor(vp.Y * 0.80), 340, 520)
		local cardW = math.clamp(math.floor(cardH * 0.58), 260, 340)

		local frame = Instance.new("Frame", overlay)
		frame.Size = UDim2.new(0, cardW, 0, cardH)
		frame.Position = UDim2.new(0.5, 0, 0.5, 0)
		frame.AnchorPoint = Vector2.new(0.5, 0.5)
		frame.BackgroundColor3 = Color3.fromRGB(10, 10, 18)
		frame.ClipsDescendants = true
		frame.ZIndex = 1602
		C.Corner(frame, Z100.Theme.Tokens.Radius.LG)
		C.Stroke(frame, p.BorderGlow, 1.5, 0.1)

		local bgGrad = Instance.new("UIGradient", frame)
		bgGrad.Rotation = 135

		local photo = Instance.new("ImageLabel", frame)
		photo.Size = UDim2.new(1, 0, 1, 0)
		photo.BackgroundTransparency = 1
		photo.ScaleType = Enum.ScaleType.Crop
		photo.ZIndex = 1603

		local topScrim = Instance.new("Frame", frame)
		topScrim.Size = UDim2.new(1, 0, 0, 88)
		topScrim.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		topScrim.BorderSizePixel = 0
		topScrim.ZIndex = 1604
		local tsG = Instance.new("UIGradient", topScrim)
		tsG.Rotation = 90
		tsG.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 0.15), NumberSequenceKeypoint.new(1, 1) })

		local botScrim = Instance.new("Frame", frame)
		botScrim.Size = UDim2.new(1, 0, 0, 140)
		botScrim.Position = UDim2.new(0, 0, 1, -140)
		botScrim.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		botScrim.BorderSizePixel = 0
		botScrim.ZIndex = 1604
		local bsG = Instance.new("UIGradient", botScrim)
		bsG.Rotation = 90
		bsG.Transparency = NumberSequence.new({ NumberSequenceKeypoint.new(0, 1), NumberSequenceKeypoint.new(1, 0.12) })

		-- Segmented Progress Bar
		local progRow = Instance.new("Frame", frame)
		progRow.Size = UDim2.new(1, -18, 0, 4)
		progRow.Position = UDim2.new(0, 9, 0, 9)
		progRow.BackgroundTransparency = 1
		progRow.ZIndex = 1608
		C.ListLayout(progRow, 4, Enum.FillDirection.Horizontal)

		local progFills = {}
		local segW = 1 / #storiesList
		for i = 1, #storiesList do
			local track = Instance.new("Frame", progRow)
			track.Size = UDim2.new(segW, -3, 1, 0)
			track.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
			track.BackgroundTransparency = 0.65
			track.BorderSizePixel = 0
			track.ZIndex = 1608
			C.Corner(track, Z100.Theme.Tokens.Radius.Pill)

			local fill = Instance.new("Frame", track)
			fill.Size = UDim2.new(0, 0, 1, 0)
			fill.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
			fill.BorderSizePixel = 0
			fill.ZIndex = 1609
			C.Corner(fill, Z100.Theme.Tokens.Radius.Pill)
			progFills[i] = fill
		end

		-- Owner Header
		local ownerBtn = Instance.new("TextButton", frame)
		ownerBtn.Size = UDim2.new(1, -106, 0, 34)
		ownerBtn.Position = UDim2.new(0, 10, 0, 18)
		ownerBtn.BackgroundTransparency = 1
		ownerBtn.Text = ""
		ownerBtn.ZIndex = 1610
		ownerBtn.MouseButton1Click:Connect(function()
			Z100.Stories.CloseViewer()
			Z100.Router.OpenProfile(uidStr)
		end)

		local oAv = Instance.new("ImageLabel", ownerBtn)
		oAv.Size = UDim2.new(0, 30, 0, 30)
		oAv.Position = UDim2.new(0, 0, 0.5, -15)
		oAv.BackgroundTransparency = 1
		oAv.ScaleType = Enum.ScaleType.Crop
		oAv.ZIndex = 1611
		C.Corner(oAv, Z100.Theme.Tokens.Radius.Pill)

		local oAcc = Util.GetAccountByUid(uidStr)
		local oProf = State.Profiles[uidStr]
		Util.LoadAvatarHeadshot(oAv, uidStr, oProf and oProf.customAvatar)

		local oTxt = Instance.new("TextLabel", ownerBtn)
		oTxt.Size = UDim2.new(1, -38, 1, 0)
		oTxt.Position = UDim2.new(0, 38, 0, 0)
		oTxt.BackgroundTransparency = 1
		oTxt.Font = Z100.Theme.Tokens.Fonts.Title
		oTxt.TextSize = 11
		oTxt.TextColor3 = Color3.fromRGB(255, 255, 255)
		oTxt.TextXAlignment = Enum.TextXAlignment.Left
		oTxt.ClipsDescendants = true
		oTxt.RichText = true
		oTxt.ZIndex = 1611

		-- 100% Roblox-Safe Close & Moderate Buttons (ZERO □ boxes)
		local closeBtn = Instance.new("TextButton", frame)
		closeBtn.Size = UDim2.new(0, 26, 0, 26)
		closeBtn.Position = UDim2.new(1, -32, 0, 22)
		closeBtn.BackgroundTransparency = 1
		closeBtn.AutoButtonColor = false
		closeBtn.Font = Z100.Theme.Tokens.Fonts.Heading
		closeBtn.TextSize = 14
		closeBtn.TextColor3 = Color3.fromRGB(255, 255, 255)
		closeBtn.Text = "X"
		closeBtn.ZIndex = 1612
		closeBtn.MouseButton1Click:Connect(Z100.Stories.CloseViewer)

		local modBtn = Instance.new("TextButton", frame)
		modBtn.Size = UDim2.new(0, 34, 0, 22)
		modBtn.Position = UDim2.new(1, -70, 0, 24)
		modBtn.BackgroundTransparency = 1
		modBtn.AutoButtonColor = false
		modBtn.Font = Z100.Theme.Tokens.Fonts.Heading
		modBtn.TextSize = 10
		modBtn.TextColor3 = canModerate and Color3.fromRGB(255, 90, 110) or Color3.fromRGB(255, 200, 90)
		modBtn.Text = canModerate and "DEL" or "RPT"
		modBtn.ZIndex = 1612

		local musicPill = Instance.new("TextLabel", frame)
		musicPill.Size = UDim2.new(1, -20, 0, 20)
		musicPill.Position = UDim2.new(0, 10, 0, 58)
		musicPill.BackgroundColor3 = Color3.fromRGB(10, 14, 24)
		musicPill.BackgroundTransparency = 0.25
		musicPill.Font = Z100.Theme.Tokens.Fonts.Title
		musicPill.TextSize = 9
		musicPill.TextColor3 = Color3.fromRGB(0, 242, 198)
		musicPill.ClipsDescendants = true
		musicPill.Visible = false
		musicPill.ZIndex = 1608
		C.Corner(musicPill, Z100.Theme.Tokens.Radius.Pill)

		local stickerLbl = Instance.new("TextLabel", frame)
		stickerLbl.Size = UDim2.new(0, 56, 0, 24)
		stickerLbl.Position = UDim2.new(1, -64, 0, 86)
		stickerLbl.BackgroundColor3 = p.Accent
		stickerLbl.BackgroundTransparency = 0.2
		stickerLbl.Font = Z100.Theme.Tokens.Fonts.Heading
		stickerLbl.TextSize = 11
		stickerLbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		stickerLbl.Visible = false
		stickerLbl.ZIndex = 1607
		C.Corner(stickerLbl, Z100.Theme.Tokens.Radius.Pill)

		local overlayLbl = Instance.new("TextLabel", frame)
		overlayLbl.Size = UDim2.new(1, -24, 0, 40)
		overlayLbl.Position = UDim2.new(0, 12, 0.48, -20)
		overlayLbl.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		overlayLbl.BackgroundTransparency = 1
		overlayLbl.Font = Z100.Theme.Tokens.Fonts.Heading
		overlayLbl.TextSize = 14
		overlayLbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		overlayLbl.TextWrapped = true
		overlayLbl.ZIndex = 1607
		C.Corner(overlayLbl, Z100.Theme.Tokens.Radius.SM)

		local prevZone = Instance.new("TextButton", frame)
		prevZone.Size = UDim2.new(0.32, 0, 0.56, 0)
		prevZone.Position = UDim2.new(0, 0, 0.18, 0)
		prevZone.BackgroundTransparency = 1
		prevZone.Text = ""
		prevZone.ZIndex = 1609

		local nextZone = Instance.new("TextButton", frame)
		nextZone.Size = UDim2.new(0.68, 0, 0.56, 0)
		nextZone.Position = UDim2.new(0.32, 0, 0.18, 0)
		nextZone.BackgroundTransparency = 1
		nextZone.Text = ""
		nextZone.ZIndex = 1609

		local capLbl = Instance.new("TextLabel", frame)
		capLbl.Size = UDim2.new(1, -20, 0, 38)
		capLbl.Position = UDim2.new(0, 10, 1, -96)
		capLbl.BackgroundColor3 = Color3.fromRGB(0, 0, 0)
		capLbl.BackgroundTransparency = 0.45
		capLbl.Font = Z100.Theme.Tokens.Fonts.Body
		capLbl.TextSize = 10
		capLbl.TextColor3 = Color3.fromRGB(255, 255, 255)
		capLbl.TextWrapped = true
		capLbl.Visible = false
		capLbl.ZIndex = 1608
		C.Corner(capLbl, Z100.Theme.Tokens.Radius.SM)

		-- Bottom Interaction Bar
		local botBar = Instance.new("Frame", frame)
		botBar.Size = UDim2.new(1, -16, 0, 44)
		botBar.Position = UDim2.new(0, 8, 1, -50)
		botBar.BackgroundTransparency = 1
		botBar.ZIndex = 1612

		local viewersBtn = nil
		if isOwner then
			viewersBtn = C.Button(botBar, {
				Size = UDim2.new(1, 0, 0, 32),
				Position = UDim2.new(0, 0, 0.5, -16),
				Variant = "secondary",
				Text = "Viewers (Loading...)",
				TextSize = 10,
				ZIndex = 1613,
			})
		else
			C.ListLayout(botBar, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

			C.Button(botBar, {
				Size = UDim2.new(0.30, 0, 0, 30),
				Variant = "primary",
				Text = "Reply",
				TextSize = 10,
				ZIndex = 1613,
				OnClick = function()
					paused = true
					Z100.Stories.CloseViewer()
					local ok, reason = Backend.CanMessageUser(uidStr)
					if not ok then
						Z100.UI.ShowToast("DM Restricted", reason, p.Danger, uidStr)
						return
					end
					Util.RegisterAccount(oAcc.Username, oAcc.DisplayName, tonumber(uidStr) or 1)
					local key = oAcc.Username:lower()
					State.Cache.DMs[key] = State.Cache.DMs[key] or {}
					State.ChatSubMode = "DM"
					State.ActiveDM = key
					Z100.Router.Navigate("Messages")
				end,
			})

			for _, tag in ipairs({ "HOT", "LOVE", "LOL", "WOW", "GG" }) do
				C.Button(botBar, {
					Size = UDim2.new(0, 34, 0, 28),
					Radius = Z100.Theme.Tokens.Radius.Pill,
					Variant = "secondary",
					Text = tag,
					TextSize = 8,
					ZIndex = 1613,
					OnClick = function()
						Backend.ReactToStory(storiesList[curIdx], tag)
						Z100.UI.ShowToast("Reaction Sent", "Reacted [" .. tag .. "] to @" .. oAcc.Username .. "'s story", p.Accent, uidStr)
					end,
				})
			end
		end

		local function openViewersPopup(storyObj)
			paused = true
			if frame:FindFirstChild("ZaynV100_ViewersModal") then frame.ZaynV100_ViewersModal:Destroy() end
			local vm = Instance.new("Frame", frame)
			vm.Name = "ZaynV100_ViewersModal"
			vm.Size = UDim2.new(1, -16, 0, 210)
			vm.Position = UDim2.new(0, 8, 1, -218)
			vm.BackgroundColor3 = p.Surface
			vm.ClipsDescendants = true
			vm.ZIndex = 1620
			C.Corner(vm, Z100.Theme.Tokens.Radius.MD)
			C.Stroke(vm, p.BorderGlow, 1.3, 0.1)

			local vh = Instance.new("TextLabel", vm)
			vh.Size = UDim2.new(1, -36, 0, 28); vh.Position = UDim2.new(0, 10, 0, 4); vh.BackgroundTransparency = 1
			vh.Font = Z100.Theme.Tokens.Fonts.Heading; vh.TextSize = 11; vh.TextColor3 = p.Accent; vh.TextXAlignment = Enum.TextXAlignment.Left
			vh.Text = "Story Viewers"; vh.ZIndex = 1621

			local vx = Instance.new("TextButton", vm)
			vx.Size = UDim2.new(0, 24, 0, 24); vx.Position = UDim2.new(1, -28, 0, 6); vx.BackgroundTransparency = 1; vx.AutoButtonColor = false
			vx.Font = Z100.Theme.Tokens.Fonts.Heading; vx.TextSize = 13; vx.TextColor3 = p.TextSecondary; vx.Text = "X"; vx.ZIndex = 1621
			vx.MouseButton1Click:Connect(function() vm:Destroy(); paused = false; storyStartClock = os.clock() end)

			local vs = Instance.new("ScrollingFrame", vm)
			vs.Size = UDim2.new(1, -12, 1, -38); vs.Position = UDim2.new(0, 6, 0, 34); vs.BackgroundTransparency = 1; vs.ScrollBarThickness = 2; vs.ZIndex = 1621
			local vl = C.ListLayout(vs, 4)
			C.AttachAutoCanvas(vs, vl, 8)

			task.spawn(function()
				local viewers = Backend.FetchStoryViewers(storyObj.id)
				if not vs or not vs.Parent then return end
				if #viewers == 0 then
					local em = Instance.new("TextLabel", vs)
					em.Size = UDim2.new(1, 0, 0, 34); em.BackgroundTransparency = 1; em.Font = Z100.Theme.Tokens.Fonts.Body
					em.TextSize = 10; em.TextColor3 = p.TextMuted; em.Text = "No viewers yet."; em.ZIndex = 1622
					return
				end
				for idx, v in ipairs(viewers) do
					local vb = C.Button(vs, {
						Size = UDim2.new(1, -4, 0, 32),
						Variant = "secondary",
						Text = "@" .. v.username .. " | " .. Util.TimeAgo(v.viewedAt),
						TextSize = 9,
						LayoutOrder = idx,
						ZIndex = 1622,
						OnClick = function()
							Z100.Stories.CloseViewer()
							Z100.Router.OpenProfile(v.uid)
						end,
					})
					vb.TextXAlignment = Enum.TextXAlignment.Left
					C.Padding(vb, 0, 6, 0, 8)
				end
			end)
		end

		local function showStoryAt(idx)
			if viewerSessionSeq ~= mySession or not frame or not frame.Parent then return end
			if idx < 1 then idx = 1 end
			if idx > #storiesList then
				Z100.Stories.CloseViewer()
				return
			end
			curIdx = idx
			storyStartClock = os.clock()
			local st = storiesList[curIdx]

			for i = 1, #progFills do
				progFills[i].Size = UDim2.new(i < curIdx and 1 or 0, 0, 1, 0)
			end

			local bgObj = Z100.Stories.BackgroundMap[st.bgHex] or Z100.Stories.Backgrounds[1]
			frame.BackgroundColor3 = bgObj.c1
			bgGrad.Color = ColorSequence.new(bgObj.c1, bgObj.c2)
			Util.LoadImageSafe(photo, st.imageRef)

			oTxt.Text = Util.EscapeRichText(tostring(st.ownerDisplay or oAcc.DisplayName)) .. "\n"
				.. Util.RichFont("@" .. tostring(st.ownerName or oAcc.Username) .. " | " .. Util.TimeAgo(st.createdAt), Color3.fromRGB(194, 192, 224), 9)

			stickerLbl.Text = tostring(st.sticker or "")
			stickerLbl.Visible = (stickerLbl.Text ~= "")
			overlayLbl.Text = tostring(st.overlayText or "")
			overlayLbl.BackgroundTransparency = (overlayLbl.Text ~= "") and 0.45 or 1

			capLbl.Text = tostring(st.caption or "")
			capLbl.Visible = (capLbl.Text ~= "")

			Z100.Music.StopAudio("ZaynV100_StoryAudio")
			if type(st.music) == "table" and tostring(st.music.videoId or "") ~= "" then
				musicPill.Visible = true
				musicPill.Text = "MP3: " .. tostring(st.music.title or "Track") .. " - " .. tostring(st.music.artist or "YouTube")
				if State.Prefs.StoryAudioEnabled and not State.Prefs.MuteAllAudio then
					Z100.Music.PlayOnlineTrack(st.music, "ZaynV100_StoryAudio", function(playState, detail)
						if not musicPill or not musicPill.Parent then return end
						if playState == "error" then
							musicPill.Text = "Err: " .. tostring(detail):sub(1, 32)
						end
					end)
				end
			else
				musicPill.Visible = false
			end

			Backend.RecordStoryView(st.id)

			if isOwner and viewersBtn then
				viewersBtn.Text = "Viewers (...)"
				task.spawn(function()
					local vs = Backend.FetchStoryViewers(st.id)
					if viewersBtn and viewersBtn.Parent and storiesList[curIdx] == st then
						viewersBtn.Text = "Viewers (" .. tostring(#vs) .. ") - Tap to view"
					end
				end)
			end
		end

		if viewersBtn then
			viewersBtn.MouseButton1Click:Connect(function()
				openViewersPopup(storiesList[curIdx])
			end)
		end

		modBtn.MouseButton1Click:Connect(function()
			local st = storiesList[curIdx]
			if canModerate then
				task.spawn(function()
					local ok, msg = Backend.DeleteStory(st.ownerUid, st.id)
					Z100.Stories.CloseViewer()
					Z100.UI.ShowToast(ok and "Story Deleted" or "Error", msg, p.Danger)
					if State.ActiveScreen == "Stories" then Z100.Router.Navigate("Stories") end
				end)
			else
				paused = true
				Z100.Stories.CloseViewer()
				C.PromptDialog("Report Story", "Reason for reporting this story...", "Report", function(reason)
					local ok, err = Backend.ReportStory(st, reason)
					Z100.UI.ShowToast(ok and "Story Reported" or "Error", ok and "Flagged for Admin review." or err, p.Warning)
				end)
			end
		end)

		prevZone.MouseButton1Click:Connect(function() showStoryAt(curIdx - 1) end)
		nextZone.MouseButton1Click:Connect(function() showStoryAt(curIdx + 1) end)

		showStoryAt(curIdx)

		Z100.Stories._progressAnimId = Z100.Anim.Register(frame, function()
			if paused or viewerSessionSeq ~= mySession then return end
			local elapsed = os.clock() - storyStartClock
			local pct = math.clamp(elapsed / STORY_DURATION, 0, 1)
			if progFills[curIdx] then
				progFills[curIdx].Size = UDim2.new(pct, 0, 1, 0)
			end
			if elapsed >= STORY_DURATION then
				showStoryAt(curIdx + 1)
			end
		end, false)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 12 / 15 : 100% FREE ONLINE MUSIC STUDIO (YT SEARCH, DECK & LIBRARY)
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Music = Z100.Music

	local studioRenderSeq = 0
	local studioDeckAnimId = nil

	local function stopDeckAnim()
		if studioDeckAnimId then
			Z100.Anim.Unregister(studioDeckAnimId)
			studioDeckAnimId = nil
		end
	end

	function Z100.Screens.RenderMusicStudio(host)
		if not host or not host.Parent then return end

		studioRenderSeq = studioRenderSeq + 1
		local mySeq = studioRenderSeq
		stopDeckAnim()

		local p = Z100.Theme.Get()
		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "MUSIC STUDIO (FREE)" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Free YouTube MP3 Search, Player & Story Audio" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_MusicStudioScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = Color3.fromRGB(0, 232, 192)
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local skel = C.LoadingSkeleton(scroll, 3, 60, 1)

		task.spawn(function()
			Backend.FetchEntitlements(Z100.MyUid, false)
			local canBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
			local myTracks = Backend.FetchMyMusicLibrary(true)

			if studioRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			local customStartSec = 0
			local customVolPct = math.floor((tonumber(State.Prefs.MusicVolume) or 0.7) * 100)

			-- ============================================================= --
			-- 1. LIVE NOW-PLAYING MP3 DECK
			-- ============================================================= --
			local deck = C.Card(scroll, {
				Name = "MusicNowPlayingDeck",
				LayoutOrder = 1,
				FixedHeight = true,
				Size = UDim2.new(1, 0, 0, 74),
				BackgroundColor3 = p.IsLight and Color3.fromRGB(236, 246, 248) or Color3.fromRGB(11, 18, 28),
				StrokeColor = Color3.fromRGB(0, 228, 188),
				StrokeThickness = 1.3,
				Padding = false,
				UseList = false,
				ZIndex = 24,
			})

			local deckThumb = Instance.new("ImageLabel", deck)
			deckThumb.Size = UDim2.new(0, 44, 0, 44)
			deckThumb.Position = UDim2.new(0, 8, 0, 9)
			deckThumb.BackgroundColor3 = p.BgRoot
			deckThumb.ScaleType = Enum.ScaleType.Crop
			deckThumb.Image = "rbxthumb://type=Asset&id=88879794421294&w=150&h=150"
			deckThumb.ZIndex = 25
			C.Corner(deckThumb, Z100.Theme.Tokens.Radius.XS)

			local deckTitle = Instance.new("TextLabel", deck)
			deckTitle.Size = UDim2.new(1, -124, 0, 18)
			deckTitle.Position = UDim2.new(0, 60, 0, 9)
			deckTitle.BackgroundTransparency = 1
			deckTitle.Font = Z100.Theme.Tokens.Fonts.Heading
			deckTitle.TextSize = 11
			deckTitle.TextColor3 = p.IsLight and Color3.fromRGB(0, 148, 122) or Color3.fromRGB(0, 240, 198)
			deckTitle.TextXAlignment = Enum.TextXAlignment.Left
			deckTitle.ClipsDescendants = true
			deckTitle.Text = "FREE MUSIC STUDIO | Ready"
			deckTitle.ZIndex = 25

			local deckSub = Instance.new("TextLabel", deck)
			deckSub.Size = UDim2.new(1, -124, 0, 15)
			deckSub.Position = UDim2.new(0, 60, 0, 29)
			deckSub.BackgroundTransparency = 1
			deckSub.Font = Z100.Theme.Tokens.Fonts.Body
			deckSub.TextSize = 9
			deckSub.TextColor3 = p.TextSecondary
			deckSub.TextXAlignment = Enum.TextXAlignment.Left
			deckSub.ClipsDescendants = true
			deckSub.Text = "Search any song online below to play or attach."
			deckSub.ZIndex = 25

			local progTrack = Instance.new("Frame", deck)
			progTrack.Size = UDim2.new(1, -16, 0, 5)
			progTrack.Position = UDim2.new(0, 8, 1, -12)
			progTrack.BackgroundColor3 = p.IsLight and Color3.fromRGB(205, 222, 230) or Color3.fromRGB(26, 36, 52)
			progTrack.BorderSizePixel = 0
			progTrack.ZIndex = 25
			C.Corner(progTrack, Z100.Theme.Tokens.Radius.Pill)

			local progFill = Instance.new("Frame", progTrack)
			progFill.Size = UDim2.new(0, 0, 1, 0)
			progFill.BackgroundColor3 = Color3.fromRGB(0, 212, 175)
			progFill.BorderSizePixel = 0
			progFill.ZIndex = 26
			C.Corner(progFill, Z100.Theme.Tokens.Radius.Pill)

			C.Button(deck, {
				Size = UDim2.new(0, 54, 0, 28),
				Position = UDim2.new(1, -62, 0, 14),
				Variant = "danger",
				Text = "Stop",
				TextSize = 9,
				ZIndex = 26,
				OnClick = function()
					stopDeckAnim()
					Music.StopAudio("ZaynV100_MusicAudio")
					deckTitle.Text = "FREE MUSIC STUDIO | Stopped"
					deckSub.Text = "Playback stopped."
					progFill.Size = UDim2.new(0, 0, 1, 0)
				end,
			})

			local function playTrackOnDeck(trackObj)
				stopDeckAnim()
				if trackObj.thumbnail and trackObj.thumbnail ~= "" then
					Util.LoadImageSafe(deckThumb, trackObj.thumbnail)
				end

				local cloneTrack = {
					videoId = trackObj.videoId,
					title = trackObj.title,
					artist = trackObj.artist,
					duration = trackObj.duration,
					thumbnail = trackObj.thumbnail,
					mp3Url = trackObj.mp3Url,
					startTime = tonumber(trackObj.startTime) or customStartSec,
					volume = tonumber(trackObj.volume) or math.clamp(customVolPct / 100, 0, 1),
				}

				Music.PlayOnlineTrack(cloneTrack, "ZaynV100_MusicAudio", function(st, detail)
					if not deck or not deck.Parent then return end
					if st == "loading" then
						deckTitle.Text = "Loading: " .. tostring(cloneTrack.title):sub(1, 20)
						deckSub.Text = tostring(detail)
						progFill.Size = UDim2.new(0, 0, 1, 0)
					elseif st == "error" or st == "muted" then
						deckTitle.Text = "Err: " .. tostring(cloneTrack.title):sub(1, 22)
						deckSub.Text = tostring(detail)
						progFill.Size = UDim2.new(0, 0, 1, 0)
						Z100.UI.ShowToast("Music Playback", tostring(detail), p.Warning)
					elseif st == "playing" then
						local totalLen = tonumber(detail) or tonumber(cloneTrack.duration) or 0
						deckTitle.Text = "Playing: " .. tostring(cloneTrack.title):sub(1, 22)
						studioDeckAnimId = Z100.Anim.Register(deck, function()
							local snd = Music.ActiveSound
							if not snd or not snd.Parent or not snd.IsPlaying then return end
							local tl = math.max(1, snd.TimeLength > 0 and snd.TimeLength or totalLen)
							local pos = snd.TimePosition
							progFill.Size = UDim2.new(math.clamp(pos / tl, 0, 1), 0, 1, 0)
							deckSub.Text = string.format("%s | %s / %s | Vol %d%%",
								tostring(cloneTrack.artist or "YT"):sub(1, 14),
								Util.FormatDuration(pos),
								Util.FormatDuration(tl),
								math.floor((snd.Volume or 0.7) * 100))
						end, false)
					end
				end)
			end

			-- ============================================================= --
			-- 2. ONLINE YOUTUBE SEARCH & CLIP TUNING CARD
			-- ============================================================= --
			local searchCard = C.Card(scroll, { Name = "MusicSearchCard", LayoutOrder = 2, ZIndex = 24 })
			C.SectionHeader(searchCard, "Online YouTube Music Search", "100% FREE | Works on All Devices", 1)

			local sRow = Instance.new("Frame", searchCard)
			sRow.Size = UDim2.new(1, 0, 0, 32)
			sRow.BackgroundTransparency = 1
			sRow.LayoutOrder = 2
			sRow.ZIndex = 25

			local _, searchBox = C.TextInput(sRow, {
				Size = UDim2.new(1, -70, 1, 0),
				Placeholder = "Search song title, artist, or YT link...",
				ZIndex = 26,
			})

			local tuneRow = Instance.new("Frame", searchCard)
			tuneRow.Size = UDim2.new(1, 0, 0, 30)
			tuneRow.BackgroundTransparency = 1
			tuneRow.LayoutOrder = 3
			tuneRow.ZIndex = 25

			C.TextInput(tuneRow, {
				Size = UDim2.new(0.49, -2, 1, 0),
				Height = 30,
				Placeholder = "Start Sec (0)",
				Text = tostring(customStartSec),
				ZIndex = 26,
				OnChange = function(v) customStartSec = math.max(0, tonumber(v) or 0) end,
			})

			local volWrap = C.TextInput(tuneRow, {
				Size = UDim2.new(0.49, -2, 1, 0),
				Height = 30,
				Placeholder = "Vol 0-100 (70)",
				Text = tostring(customVolPct),
				ZIndex = 26,
				OnChange = function(v) customVolPct = math.clamp(tonumber(v) or 70, 0, 100) end,
			})
			volWrap.Position = UDim2.new(0.51, 2, 0, 0)

			local resultsWrap = Instance.new("Frame", searchCard)
			resultsWrap.Size = UDim2.new(1, 0, 0, 0)
			resultsWrap.AutomaticSize = Enum.AutomaticSize.Y
			resultsWrap.BackgroundTransparency = 1
			resultsWrap.LayoutOrder = 4
			resultsWrap.ZIndex = 25
			C.ListLayout(resultsWrap, 5)

			local function renderSearchResults(tracks)
				for _, ch in ipairs(resultsWrap:GetChildren()) do
					if not ch:IsA("UIListLayout") then ch:Destroy() end
				end
				if type(tracks) ~= "table" or #tracks == 0 then return end

				for idx, tr in ipairs(tracks) do
					local row = Instance.new("Frame", resultsWrap)
					row.Size = UDim2.new(1, 0, 0, 50)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = idx
					row.ZIndex = 26
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local th = Instance.new("ImageLabel", row)
					th.Size = UDim2.new(0, 36, 0, 36)
					th.Position = UDim2.new(0, 6, 0.5, -18)
					th.BackgroundColor3 = p.BgRoot
					th.ScaleType = Enum.ScaleType.Crop
					th.ZIndex = 27
					C.Corner(th, Z100.Theme.Tokens.Radius.XS)
					Util.LoadImageSafe(th, tr.thumbnail)

					local rightReserve = canBroadcast and 172 or 132
					local lbl = Instance.new("TextLabel", row)
					lbl.Size = UDim2.new(1, -(rightReserve + 46), 1, -6)
					lbl.Position = UDim2.new(0, 48, 0, 3)
					lbl.BackgroundTransparency = 1
					lbl.Font = Z100.Theme.Tokens.Fonts.Body
					lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary
					lbl.TextXAlignment = Enum.TextXAlignment.Left
					lbl.ClipsDescendants = true
					lbl.RichText = true
					lbl.ZIndex = 27
					lbl.Text = "<b>" .. Util.EscapeRichText(tostring(tr.title):sub(1, 20)) .. "</b>\n"
						.. Util.RichFont(tostring(tr.artist):sub(1, 14) .. " | " .. Util.FormatDuration(tr.duration), p.TextSecondary, 9)

					local xOff = -4
					if canBroadcast then
						C.Button(row, {
							Size = UDim2.new(0, 34, 0, 26),
							Position = UDim2.new(1, xOff - 34, 0.5, -13),
							Variant = "danger",
							Text = "LIVE",
							TextSize = 8,
							ZIndex = 27,
							OnClick = function()
								task.spawn(function()
									Z100.UI.ShowToast("Syncing Server...", "Pre-caching & locking beat for all users in this server...", Color3.fromRGB(0, 235, 195))
									local ok, msg = Z100.BroadcastMusic.AdminStart(tr.videoId, customVolPct)
									Z100.UI.ShowToast(ok and "Server Radio Live" or "Error", msg, ok and Color3.fromRGB(0, 235, 195) or p.Danger)
								end)
							end,
						})
						xOff = xOff - 38
					end

					C.Button(row, {
						Size = UDim2.new(0, 38, 0, 26),
						Position = UDim2.new(1, xOff - 38, 0.5, -13),
						Variant = "secondary",
						Text = "Story",
						TextSize = 8,
						ZIndex = 27,
						OnClick = function()
							stopDeckAnim()
							Music.StopAudio("ZaynV100_MusicAudio")
							tr.startTime = customStartSec
							tr.volume = math.clamp(customVolPct / 100, 0, 1)
							Z100.Stories.SetDraftMusic(tr)
							Z100.UI.ShowToast("Attached to Story", tostring(tr.title) .. " loaded in Story Editor!", p.Success)
							Z100.Router.Navigate("StoryEditor")
						end,
					})
					xOff = xOff - 42

					C.Button(row, {
						Size = UDim2.new(0, 42, 0, 26),
						Position = UDim2.new(1, xOff - 42, 0.5, -13),
						Variant = "success",
						Text = "+Save",
						TextSize = 9,
						ZIndex = 27,
						OnClick = function()
							task.spawn(function()
								local ok, res = Backend.SaveTrackToLibrary(tr, customStartSec, customVolPct / 100)
								Z100.UI.ShowToast(ok and "Saved to Library" or "Error", ok and tostring(res.title) or tostring(res), ok and p.Success or p.Danger)
								if ok then Z100.Router.Navigate("MusicStudio") end
							end)
						end,
					})
					xOff = xOff - 46

					C.Button(row, {
						Size = UDim2.new(0, 34, 0, 26),
						Position = UDim2.new(1, xOff - 34, 0.5, -13),
						Variant = "primary",
						Text = "Play",
						TextSize = 9,
						ZIndex = 27,
						OnClick = function() playTrackOnDeck(tr) end,
					})
				end
			end

			local searchBusy = false
			local searchBtn
			local function doSearch()
				if searchBusy then return end
				local q = searchBox.Text:match("^%s*(.-)%s*$") or ""
				if q == "" then return end
				searchBusy = true
				searchBtn.Text = "..."
				for _, ch in ipairs(resultsWrap:GetChildren()) do
					if not ch:IsA("UIListLayout") then ch:Destroy() end
				end
				local resSkel = C.LoadingSkeleton(resultsWrap, 3, 44, 1)

				task.spawn(function()
					local ok, tracks, err = Music.SearchOnline(q)
					searchBusy = false
					if searchBtn and searchBtn.Parent then searchBtn.Text = "Find" end
					if resSkel and resSkel.Parent then resSkel:Destroy() end
					if not resultsWrap or not resultsWrap.Parent then return end

					if ok and #tracks > 0 then
						renderSearchResults(tracks)
					else
						C.ErrorState(resultsWrap, tostring(err or "No songs found."), doSearch, 1)
					end
				end)
			end

			searchBtn = C.Button(sRow, {
				Size = UDim2.new(0, 64, 1, 0),
				Position = UDim2.new(1, -64, 0, 0),
				Variant = "primary",
				Text = "Find",
				TextSize = 10,
				ZIndex = 26,
				OnClick = doSearch,
			})
			searchBox.FocusLost:Connect(function(enter) if enter then doSearch() end end)

			if #State.MusicSearchResults > 0 then
				renderSearchResults(State.MusicSearchResults)
			end

			-- ============================================================= --
			-- 3. MY MUSIC CLOUD LIBRARY (100% FREE)
			-- ============================================================= --
			local libCard = C.Card(scroll, {
				Name = "MyMusicLibraryCard",
				LayoutOrder = 3,
				StrokeColor = Color3.fromRGB(0, 198, 165),
				ZIndex = 24,
			})

			C.SectionHeader(libCard, "My Music Library (" .. tostring(#myTracks) .. ")", "Saved songs ready for playback & Stories", 1)

			if #myTracks == 0 then
				C.EmptyState(libCard, "MP3", "Your Library is Empty", "Search any song above and tap '+Save' to build your playlist.", nil, nil, 2)
			else
				for idx, tr in ipairs(myTracks) do
					local row = Instance.new("Frame", libCard)
					row.Size = UDim2.new(1, 0, 0, 46)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = idx + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local info = Instance.new("TextLabel", row)
					info.Size = UDim2.new(1, -142, 1, -6)
					info.Position = UDim2.new(0, 8, 0, 3)
					info.BackgroundTransparency = 1
					info.Font = Z100.Theme.Tokens.Fonts.Body
					info.TextSize = 10
					info.TextColor3 = p.TextPrimary
					info.TextXAlignment = Enum.TextXAlignment.Left
					info.ClipsDescendants = true
					info.RichText = true
					info.ZIndex = 26
					info.Text = "<b>" .. Util.EscapeRichText(tostring(tr.title):sub(1, 22)) .. "</b>\n"
						.. Util.RichFont(tostring(tr.artist or "YT"):sub(1, 14) .. " | " .. math.floor(tonumber(tr.startTime) or 0) .. "s", p.TextSecondary, 9)

					C.Button(row, {
						Size = UDim2.new(0, 34, 0, 26),
						Position = UDim2.new(1, -132, 0.5, -13),
						Variant = "primary",
						Text = "Play",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function() playTrackOnDeck(tr) end,
					})

					C.Button(row, {
						Size = UDim2.new(0, 52, 0, 26),
						Position = UDim2.new(1, -94, 0.5, -13),
						Variant = "secondary",
						Text = "Story",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function()
							stopDeckAnim()
							Music.StopAudio("ZaynV100_MusicAudio")
							Z100.Stories.SetDraftMusic(tr)
							Z100.UI.ShowToast("Attached to Story", tostring(tr.title) .. " loaded in Story Editor!", p.Success)
							Z100.Router.Navigate("StoryEditor")
						end,
					})

					C.Button(row, {
						Size = UDim2.new(0, 34, 0, 26),
						Position = UDim2.new(1, -38, 0.5, -13),
						Variant = "danger",
						Text = "DEL",
						TextSize = 9,
						ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								Backend.RemoveTrackFromLibrary(tr.id)
								Z100.Router.Navigate("MusicStudio")
							end)
						end,
					})
				end
			end
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 13 / 15 : MESSAGES, MENTION HIGHLIGHT, 200+ STICKERS & SMART TYPING
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local RunService = Z100.Services.Run
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Crypto = Z100.Crypto
	local DB = Z100.DB
	local Nodes = Z100.Nodes

	local chatRefs = {
		Scroll = nil,
		TextBox = nil,
		SendBtn = nil,
		ReplyBar = nil,
		ReplyTxt = nil,
		TypingBar = nil,
		TypingLbl = nil,
		JumpBtn = nil,
		StickerTray = nil,
		VaultTray = nil,
		SubTitleLbl = nil,
		TabBar = nil,
	}

	-- ===================================================================== --
	-- [SECTION A : READ RECEIPTS, INBOX RED DOT, SMART TYPING & LOCK STATE]
	-- ===================================================================== --
	function Z100.Chat.GetLastRead(dmKey)
		local tbl = Util.ReadLocalJSON(Z100.LocalFiles.LastRead, {})
		if not dmKey then return tbl end
		return tonumber(tbl[dmKey]) or 0
	end

	function Z100.Chat.SetLastRead(dmKey, ts)
		local tbl = Util.ReadLocalJSON(Z100.LocalFiles.LastRead, {})
		tbl[dmKey] = ts
		Util.WriteLocalJSON(Z100.LocalFiles.LastRead, tbl)
		if Z100.UI.UpdateBadges then Z100.UI.UpdateBadges() end
	end

	function Z100.Chat.GetUnreadCount(dmKey)
		local count, lr = 0, Z100.Chat.GetLastRead(dmKey)
		for _, msg in ipairs(State.Cache.DMs[dmKey] or {}) do
			if (tonumber(msg.Time) or 0) > lr and msg.UserID ~= Z100.Player.UserId then
				count = count + 1
			end
		end
		return count
	end

	function Z100.Chat.GetTotalUnreadDMs()
		local total = 0
		for dmKey in pairs(State.Cache.DMs) do
			total = total + Z100.Chat.GetUnreadCount(dmKey)
		end
		return total
	end

	-- Live Red Dot Updater on the Inbox Tab
	function Z100.Chat.UpdateInboxRedDot(unreadCount)
		local bar = chatRefs.TabBar
		if not bar or not bar.Parent then return end
		local inboxTab = bar:FindFirstChild("Tab_DM_Inbox")
		if not inboxTab then return end

		local count = tonumber(unreadCount) or Z100.Chat.GetTotalUnreadDMs()
		local dot = inboxTab:FindFirstChild("TabRedDot")
		if count > 0 then
			if not dot then
				dot = Instance.new("Frame", inboxTab)
				dot.Name = "TabRedDot"
				dot.Size = UDim2.new(0, 8, 0, 8)
				dot.Position = UDim2.new(1, -12, 0, 4)
				dot.BackgroundColor3 = Color3.fromRGB(255, 42, 68)
				dot.BorderSizePixel = 0
				dot.ZIndex = inboxTab.ZIndex + 2
				C.Corner(dot, Z100.Theme.Tokens.Radius.Pill)
				C.Stroke(dot, Color3.fromRGB(255, 255, 255), 1, 0.2)
			end
			dot.Visible = true
		elseif dot then
			dot.Visible = false
		end
	end

	-- Smart Live Typing Indicator (Server Chat & Direct Messages)
	function Z100.Chat.UpdateTypingIndicator()
		local bar = chatRefs.TypingBar
		local lbl = chatRefs.TypingLbl
		if not bar or not bar.Parent or not lbl then return end

		local nowTs = Util.Now()
		local ttl = tonumber(Z100.Config.Limits.TypingTTL) or 5
		local activeNames = {}

		if State.ChatSubMode == "DM" and State.ActiveDM then
			local entry = State.TypingUsers.DM[State.ActiveDM]
			if type(entry) == "table" and (nowTs - (tonumber(entry.t) or 0)) <= ttl then
				table.insert(activeNames, tostring(entry.s or Util.GetAccount(State.ActiveDM).DisplayName))
			end
		elseif State.ChatSubMode == "Server" then
			for uLow, entry in pairs(State.TypingUsers.Server or {}) do
				if uLow ~= Z100.MyNameLower and type(entry) == "table" then
					if (nowTs - (tonumber(entry.t) or 0)) <= ttl then
						table.insert(activeNames, tostring(entry.s or uLow))
					else
						State.TypingUsers.Server[uLow] = nil
					end
				end
			end
		end

		if #activeNames == 0 then
			bar.Visible = false
		elseif #activeNames == 1 then
			lbl.Text = "● " .. activeNames[1] .. " is typing..."
			bar.Visible = true
		elseif #activeNames == 2 then
			lbl.Text = "● " .. activeNames[1] .. " & " .. activeNames[2] .. " are typing..."
			bar.Visible = true
		else
			lbl.Text = "● " .. tostring(#activeNames) .. " people are typing..."
			bar.Visible = true
		end
	end

	function Z100.Chat.ClearMyTyping()
		if State.ChatSubMode == "DM" and State.ActiveDM then
			DB.DeleteAsync(Nodes.DMs .. "/" .. State.ActiveDM .. "/" .. Z100.MyNameLower .. "/_typ")
		else
			DB.DeleteAsync(Nodes.ServerChat .. "/" .. State.JobId .. "/_typ/" .. Z100.MyNameLower)
		end
	end

	-- Live DM Seen / Sent Status Updater (Updates all my DM bubbles instantly)
	function Z100.Chat.UpdateDMSeenStatus(partnerLow, seenTs)
		if not partnerLow then return end
		local ts = tonumber(seenTs) or 0
		if ts > (tonumber(State.PartnerLastRead[partnerLow]) or 0) then
			State.PartnerLastRead[partnerLow] = ts
		end
		local activeSeenTs = tonumber(State.PartnerLastRead[partnerLow]) or 0
		if State.ActiveScreen ~= "Messages" or State.ChatSubMode ~= "DM" or State.ActiveDM ~= partnerLow then
			return
		end

		local p = Z100.Theme.Get()
		for _, row in pairs(State.ActiveBubbles) do
			if row and row.Parent and row:GetAttribute("IsMyDM") == true then
				local msgTime = tonumber(row:GetAttribute("MsgTime")) or 0
				local bubble = row:FindFirstChild("MessageBubble")
				local stLbl = bubble and bubble:FindFirstChild("DMStatusLbl")
				if stLbl and stLbl:IsA("TextLabel") then
					if activeSeenTs > 0 and msgTime <= activeSeenTs then
						stLbl.Text = "Seen"
						stLbl.TextColor3 = p.Success
					else
						stLbl.Text = "Sent"
						stLbl.TextColor3 = p.TextMuted
					end
				end
			end
		end
	end

	function Z100.Chat.SetLockState(locked)
		State.IsLocked = locked == true
		local tb = chatRefs.TextBox
		local sb = chatRefs.SendBtn
		if not tb or not tb.Parent then return end
		local p = Z100.Theme.Get()
		if State.IsLocked and not Util.IsAdmin() then
			tb.TextEditable = false
			tb.Text = ""
			tb.PlaceholderText = "Server chat locked by Admin"
			tb.TextColor3 = p.Danger
			if sb and sb.Parent then sb.BackgroundColor3 = Color3.fromRGB(92, 26, 36) end
		else
			tb.TextEditable = true
			tb.PlaceholderText = (State.ChatSubMode == "DM" and State.ActiveDM)
				and ("Message @" .. Util.GetAccount(State.ActiveDM).Username .. "...")
				or "Message server or @mention..."
			tb.TextColor3 = p.TextPrimary
			if sb and sb.Parent then sb.BackgroundColor3 = p.Accent end
		end
	end

	function Z100.Chat.ScrollToBottom(force)
		task.spawn(function()
			RunService.RenderStepped:Wait()
			RunService.RenderStepped:Wait()
			local sc = chatRefs.Scroll
			if not sc or not sc.Parent then return end
			local maxY = sc.CanvasSize.Y.Offset - sc.AbsoluteWindowSize.Y
			if maxY <= 0 then
				if chatRefs.JumpBtn and chatRefs.JumpBtn.Parent then chatRefs.JumpBtn.Visible = false end
				return
			end
			if force or sc.CanvasPosition.Y >= maxY - 60 then
				sc.CanvasPosition = Vector2.new(0, maxY)
				if chatRefs.JumpBtn and chatRefs.JumpBtn.Parent then chatRefs.JumpBtn.Visible = false end
			else
				if chatRefs.JumpBtn and chatRefs.JumpBtn.Parent then chatRefs.JumpBtn.Visible = true end
			end
		end)
	end

	function Z100.Chat.CancelActionBar()
		State.ReplyingTo = nil
		State.EditingMsgID = nil
		if chatRefs.ReplyBar and chatRefs.ReplyBar.Parent then
			chatRefs.ReplyBar.Visible = false
		end
	end

	function Z100.Chat.SetReply(senderName, text, dispName)
		local pv = Util.SanitizePreviewText(text)
		if #pv > 30 then pv = pv:sub(1, 30) .. "..." end
		State.ReplyingTo = { Username = senderName, DispName = dispName, Text = pv }
		State.EditingMsgID = nil
		if chatRefs.ReplyBar and chatRefs.ReplyBar.Parent and chatRefs.ReplyTxt then
			chatRefs.ReplyTxt.Text = "Replying to <b>" .. Util.EscapeRichText(dispName) .. "</b>: " .. Util.EscapeRichText(pv)
			chatRefs.ReplyBar.Visible = true
		end
		if chatRefs.TextBox and chatRefs.TextBox.Parent then chatRefs.TextBox:CaptureFocus() end
	end

	function Z100.Chat.StartEditing(msgId, oldText)
		State.EditingMsgID = msgId
		State.ReplyingTo = nil
		if chatRefs.TextBox and chatRefs.TextBox.Parent then
			chatRefs.TextBox.Text = oldText
			chatRefs.TextBox:CaptureFocus()
		end
		if chatRefs.ReplyBar and chatRefs.ReplyBar.Parent and chatRefs.ReplyTxt then
			chatRefs.ReplyTxt.Text = "Editing: " .. Util.EscapeRichText(tostring(oldText):sub(1, 30))
			chatRefs.ReplyBar.Visible = true
		end
	end

	-- ===================================================================== --
	-- [SECTION B : MENTION DETECTOR & HIGHLIGHT FORMATTER]
	-- ===================================================================== --
	function Z100.Chat.MentionsMe(plainText)
		if type(plainText) ~= "string" or plainText == "" then return false end
		local low = plainText:lower()
		local myUser = "@" .. Z100.MyNameLower
		local myDisp = "@" .. tostring(Z100.Player.DisplayName or ""):lower()
		if low:find(myUser, 1, true) then return true end
		if #myDisp > 2 and low:find(myDisp, 1, true) then return true end
		if low:find("@everyone", 1, true) or low:find("@all", 1, true) then return true end
		return false
	end

	local function formatMentionsRich(escapedText, p)
		local hiCol = p.IsLight and Color3.fromRGB(190, 96, 0) or Color3.fromRGB(255, 224, 92)
		local hex = Util.ColorToHex(hiCol)
		return (escapedText:gsub("(@[%w_]+)", function(tag)
			return '<b><font color="#' .. hex .. '">' .. tag .. "</font></b>"
		end))
	end

	-- ===================================================================== --
	-- [SECTION C : REACTIONS, UNSEND & BUBBLE ACTION MENU (ZERO □ BOXES)]
	-- ===================================================================== --
	function Z100.Chat.UpdateBubbleReactions(msgId, rctTbl)
		local row = State.ActiveBubbles[msgId]
		if not row or not row.Parent or not row:FindFirstChild("MessageBubble") then return end
		local holder = row.MessageBubble:FindFirstChild("ReactContainer")
		if not holder then return end

		for _, ch in ipairs(holder:GetChildren()) do
			if ch:IsA("TextButton") then ch:Destroy() end
		end
		if type(rctTbl) ~= "table" then return end

		local p = Z100.Theme.Get()
		for hexKey, users in pairs(rctTbl) do
			local tag = Crypto.HexDecode(hexKey)
			if tag and type(users) == "table" then
				local cnt, iReacted = 0, false
				for uKey, val in pairs(users) do
					if val then
						cnt = cnt + 1
						if uKey == Z100.MyNameLower then iReacted = true end
					end
				end
				if cnt > 0 then
					local pill = Instance.new("TextButton", holder)
					pill.Size = UDim2.new(0, 0, 0, 18)
					pill.AutomaticSize = Enum.AutomaticSize.X
					pill.BackgroundColor3 = iReacted and p.Accent or p.SurfaceElev
					pill.BackgroundTransparency = iReacted and 0.15 or 0.2
					pill.AutoButtonColor = false
					pill.Font = Z100.Theme.Tokens.Fonts.Title
					pill.TextSize = 9
					pill.TextColor3 = iReacted and p.AccentText or p.TextPrimary
					pill.Text = tag .. " " .. tostring(cnt)
					pill.ZIndex = holder.ZIndex + 1
					C.Corner(pill, Z100.Theme.Tokens.Radius.Pill)
					C.Padding(pill, 0, 6, 0, 6)
					pill.MouseButton1Click:Connect(function()
						Z100.Chat.ToggleReaction(msgId, tag)
					end)
				end
			end
		end
	end

	function Z100.Chat.ToggleReaction(msgId, tag)
		task.spawn(function()
			local myLow = Z100.MyNameLower
			local isDM = (State.ChatSubMode == "DM" and State.ActiveDM ~= nil)
			local partner = isDM and State.ActiveDM or nil
			local basePath = isDM
				and (Nodes.DMs .. "/" .. myLow .. "/" .. partner .. "/" .. msgId .. "/_rct")
				or (Nodes.ServerChat .. "/" .. State.JobId .. "/" .. msgId .. "/_rct")

			local list = isDM and State.Cache.DMs[partner] or State.Cache.Server
			local msgRef, rct = nil, {}
			if type(list) == "table" then
				for _, item in ipairs(list) do
					if item.ID == msgId then msgRef = item; rct = item.Reactions or {}; break end
				end
			end

			local existingHex = nil
			for hexKey, users in pairs(rct) do
				if type(users) == "table" and users[myLow] then existingHex = hexKey; break end
			end

			local targetHex = Crypto.HexEncode(tag)
			if not targetHex or targetHex == "" then return end

			if existingHex == targetHex then
				rct[existingHex][myLow] = nil
				if next(rct[existingHex]) == nil then rct[existingHex] = nil end
				DB.DeleteAsync(basePath .. "/" .. existingHex .. "/" .. myLow)
				if isDM then
					DB.DeleteAsync(Nodes.DMs .. "/" .. partner .. "/" .. myLow .. "/" .. msgId .. "/_rct/" .. existingHex .. "/" .. myLow)
				end
			else
				if existingHex then
					rct[existingHex][myLow] = nil
					if next(rct[existingHex]) == nil then rct[existingHex] = nil end
					DB.DeleteAsync(basePath .. "/" .. existingHex .. "/" .. myLow)
					if isDM then
						DB.DeleteAsync(Nodes.DMs .. "/" .. partner .. "/" .. myLow .. "/" .. msgId .. "/_rct/" .. existingHex .. "/" .. myLow)
					end
				end
				rct[targetHex] = rct[targetHex] or {}
				rct[targetHex][myLow] = true
				DB.PutAsync(basePath .. "/" .. targetHex .. "/" .. myLow, true)
				if isDM then
					DB.PutAsync(Nodes.DMs .. "/" .. partner .. "/" .. myLow .. "/" .. msgId .. "/_rct/" .. targetHex .. "/" .. myLow, true)
				end
			end

			if msgRef then
				msgRef.Reactions = rct
				Z100.Chat.UpdateBubbleReactions(msgId, rct)
			end
		end)
	end

	function Z100.Chat.UnsendMsg(msgId)
		local myLow = Z100.MyNameLower
		local partner = State.ActiveDM and State.ActiveDM:lower() or ""
		if State.ChatSubMode == "DM" and partner ~= "" then
			DB.DeleteAsync(Nodes.DMs .. "/" .. myLow .. "/" .. partner .. "/" .. msgId)
			DB.DeleteAsync(Nodes.DMs .. "/" .. partner .. "/" .. myLow .. "/" .. msgId)
		else
			DB.DeleteAsync(Nodes.ServerChat .. "/" .. State.JobId .. "/" .. msgId)
		end
		if State.ActiveBubbles[msgId] then
			State.ActiveBubbles[msgId]:Destroy()
			State.ActiveBubbles[msgId] = nil
		end
		Z100.UI.ShowToast("Message Unsent", "Message removed from chat.", Z100.Theme.Get().Danger)
	end

	function Z100.Chat.OpenBubbleMenu(senderName, senderUid, text, msgId, isMe)
		if senderName == "ZARA" or senderName == "[System]" then return end
		local acc = Util.GetAccount(senderName)
		local cleanTxt = text:sub(1, 5) == "[EDT]" and text:sub(6) or text
		local isMedia = cleanTxt:match("^%[STICKER://") or cleanTxt:match("^%[MEDIA::")
		local p = Z100.Theme.Get()

		local modal = C.OpenModal({
			Name = "ZaynV100_BubbleMenu",
			Title = "Message | " .. acc.DisplayName,
			Width = 280,
		})
		if not modal then return end

		local rRow = Instance.new("Frame", modal.Body)
		rRow.Size = UDim2.new(1, 0, 0, 32)
		rRow.BackgroundColor3 = p.SurfaceElev
		rRow.LayoutOrder = 1
		rRow.ZIndex = modal.Body.ZIndex + 1
		C.Corner(rRow, Z100.Theme.Tokens.Radius.SM)
		C.ListLayout(rRow, 4, Enum.FillDirection.Horizontal, Enum.HorizontalAlignment.Center, Enum.VerticalAlignment.Center)

		for _, tag in ipairs({ "LOVE", "LOL", "HOT", "GG", "OK" }) do
			C.Button(rRow, {
				Size = UDim2.new(0, 42, 0, 24),
				Variant = "ghost",
				Text = tag,
				TextSize = 9,
				ZIndex = rRow.ZIndex + 1,
				OnClick = function()
					modal.Close()
					Z100.Chat.ToggleReaction(msgId, tag)
				end,
			})
		end

		local ord = 2
		local function opt(lbl, variant, fn)
			C.Button(modal.Body, {
				Height = 30,
				Variant = variant,
				Text = lbl,
				TextSize = 10,
				LayoutOrder = ord,
				ZIndex = modal.Body.ZIndex + 1,
				OnClick = function() modal.Close(); fn() end,
			})
			ord = ord + 1
		end

		opt("View Profile", "primary", function()
			local uNum = tonumber(senderUid)
			if uNum and uNum > 1 then
				Z100.Router.OpenProfile(uNum)
			else
				task.spawn(function()
					local res = Util.ResolveUser(senderName)
					if res and res.UserId then Z100.Router.OpenProfile(res.UserId) end
				end)
			end
		end)
		opt("Mention @" .. acc.Username, "secondary", function()
			if chatRefs.TextBox and chatRefs.TextBox.Parent then
				chatRefs.TextBox.Text = chatRefs.TextBox.Text .. "@" .. acc.Username .. " "
				chatRefs.TextBox:CaptureFocus()
			end
		end)
		opt("Reply", "secondary", function() Z100.Chat.SetReply(senderName, cleanTxt, acc.DisplayName) end)
		opt("Copy Text", "secondary", function()
			Util.CopyText(cleanTxt)
			Z100.UI.ShowToast("Copied", "Copied message to clipboard.", p.Accent)
		end)
		if isMe and msgId and not isMedia then
			opt("Edit Message", "secondary", function() Z100.Chat.StartEditing(msgId, cleanTxt) end)
		end
		if isMe and msgId then
			opt("Unsend Message", "danger", function() Z100.Chat.UnsendMsg(msgId) end)
		end
	end

	-- ===================================================================== --
	-- [SECTION D : MESSAGE BUBBLE RENDERER (MENTION & SYSTEM HIGHLIGHT)]
	-- ===================================================================== --
	function Z100.Chat.RenderBubble(senderName, senderUid, msgText, ts, msgId, edited, reactions)
		local scroll = chatRefs.Scroll
		if not scroll or not scroll.Parent then return end

		local p = Z100.Theme.Get()
		local isMe = tostring(senderName):lower() == Z100.MyNameLower
		local isSystem = (senderName == "ZARA" or senderName == "[System]")
		local isDMMode = (State.ChatSubMode == "DM" and State.ActiveDM ~= nil)
		local uidNum = tonumber(senderUid) or 0

		if not isMe and not isSystem and uidNum > 1 and Backend.IsBlocked(uidNum) then
			return
		end

		local emptyCard = scroll:FindFirstChild("V100EmptyState")
		if emptyCard then emptyCard:Destroy() end

		local rplUser, rplBody, body = tostring(msgText or ""):match("^%[RPL::(.-)::(.-)::RPL%]%s*(.*)")
		if not rplUser then body = tostring(msgText or "") end
		local isEdited = edited == true
		if body:sub(1, 5) == "[EDT]" then isEdited = true; body = body:sub(6) end

		local mentionsMe = (not isMe) and (not isSystem) and Z100.Chat.MentionsMe(body)

		local row = Instance.new("Frame", scroll)
		row.Size = UDim2.new(1, 0, 0, 0)
		row.AutomaticSize = Enum.AutomaticSize.Y
		row.BackgroundTransparency = 1
		row.ZIndex = scroll.ZIndex + 1
		row:SetAttribute("MsgTime", tonumber(ts) or 0)
		row:SetAttribute("IsMyDM", isMe and isDMMode)
		if msgId then State.ActiveBubbles[msgId] = row end

		local avWrap = Instance.new("Frame", row)
		avWrap.Size = UDim2.new(0, 28, 0, 28)
		avWrap.BackgroundColor3 = p.BgRoot
		avWrap.AnchorPoint = isMe and Vector2.new(1, 0) or Vector2.new(0, 0)
		avWrap.Position = isMe and UDim2.new(1, -2, 0, 2) or UDim2.new(0, 2, 0, 2)
		avWrap.ZIndex = row.ZIndex + 1
		C.Corner(avWrap, Z100.Theme.Tokens.Radius.Pill)

		local avBtn = Instance.new("ImageButton", avWrap)
		avBtn.Size = UDim2.new(1, -2, 1, -2)
		avBtn.Position = UDim2.new(0.5, 0, 0.5, 0)
		avBtn.AnchorPoint = Vector2.new(0.5, 0.5)
		avBtn.BackgroundTransparency = 1
		avBtn.ScaleType = Enum.ScaleType.Crop
		avBtn.ZIndex = avWrap.ZIndex + 1
		C.Corner(avBtn, Z100.Theme.Tokens.Radius.Pill)

		if isSystem then
			avBtn.Image = "rbxthumb://type=Asset&id=88879794421294&w=150&h=150"
		else
			local prof = uidNum > 1 and State.Profiles[tostring(uidNum)] or nil
			Util.LoadAvatarHeadshot(avBtn, uidNum, prof and prof.customAvatar)
			if prof and prof.decoration and prof.decoration ~= "none" then
				Z100.Anim.ApplyAvatarDecoration(avWrap, prof.decoration, true)
			end
		end

		avBtn.MouseButton1Click:Connect(function()
			if isSystem then return end
			if uidNum > 1 then
				Z100.Router.OpenProfile(uidNum)
			else
				task.spawn(function()
					local res = Util.ResolveUser(senderName)
					if res and res.UserId then Z100.Router.OpenProfile(res.UserId) end
				end)
			end
		end)

		-- Mention Highlighted Bubble & System Welcome Bubble Styling
		local bubbleBg = isMe and p.BubbleMe or p.BubbleOther
		local bubbleStroke = isMe and p.Accent or p.Border
		local strokeThick = 1.0
		local strokeTrans = isMe and 0.45 or 0.55

		if isSystem then
			bubbleBg = p.IsLight and Color3.fromRGB(255, 248, 224) or Color3.fromRGB(26, 22, 12)
			bubbleStroke = p.Gold
			strokeThick = 1.4
			strokeTrans = 0.15
		elseif mentionsMe then
			bubbleBg = p.IsLight and Color3.fromRGB(255, 242, 204) or Color3.fromRGB(54, 40, 12)
			bubbleStroke = Color3.fromRGB(255, 204, 48)
			strokeThick = 1.8
			strokeTrans = 0.05
		end

		local bubble = Instance.new("Frame", row)
		bubble.Name = "MessageBubble"
		bubble.AutomaticSize = Enum.AutomaticSize.XY
		bubble.AnchorPoint = isMe and Vector2.new(1, 0) or Vector2.new(0, 0)
		bubble.Position = isMe and UDim2.new(1, -36, 0, 0) or UDim2.new(0, 36, 0, 0)
		bubble.BackgroundColor3 = bubbleBg
		bubble.BorderSizePixel = 0
		bubble.ClipsDescendants = true
		bubble.Active = true
		bubble.ZIndex = row.ZIndex + 1
		C.Corner(bubble, Z100.Theme.Tokens.Radius.SM)
		C.Stroke(bubble, bubbleStroke, strokeThick, strokeTrans)

		Instance.new("UISizeConstraint", bubble).MaxSize = Vector2.new(270, 9999)
		C.ListLayout(bubble, 2)
		C.Padding(bubble, 6, 10, 6, 10)

		local acc = Util.GetAccount(senderName)
		local displayHeader = (senderName == "[System]") and "[System]" or (isSystem and "ZAYN SYSTEM" or acc.DisplayName)
		local headColor = isSystem and p.Gold or (mentionsMe and Color3.fromRGB(255, 204, 48) or (isMe and (p.IsLight and p.Accent or Color3.fromRGB(228, 212, 255)) or p.Accent))

		local headLbl = Instance.new("TextLabel", bubble)
		headLbl.AutomaticSize = Enum.AutomaticSize.XY
		headLbl.BackgroundTransparency = 1
		headLbl.Font = Z100.Theme.Tokens.Fonts.Title
		headLbl.TextSize = 10
		headLbl.TextColor3 = headColor
		headLbl.RichText = true
		headLbl.LayoutOrder = 1
		headLbl.ZIndex = bubble.ZIndex + 1
		local mentionBadge = mentionsMe and (" " .. Util.RichFont("[MENTION]", Color3.fromRGB(255, 198, 42), 8)) or ""
		headLbl.Text = Util.EscapeRichText(displayHeader) .. mentionBadge
			.. "  " .. Util.RichFont(Util.TimeAgo(ts), p.TextMuted, 9)

		Util.RegisterTimeLabel(headLbl, displayHeader, ts)

		if rplUser then
			local rAcc = Util.GetAccount(rplUser)
			local rBox = Instance.new("Frame", bubble)
			rBox.AutomaticSize = Enum.AutomaticSize.XY
			rBox.BackgroundColor3 = p.BgRoot
			rBox.BackgroundTransparency = 0.45
			rBox.LayoutOrder = 2
			rBox.ZIndex = bubble.ZIndex + 1
			C.Corner(rBox, Z100.Theme.Tokens.Radius.XS)
			C.Padding(rBox, 2, 6, 2, 6)
			local rt = Instance.new("TextLabel", rBox)
			rt.AutomaticSize = Enum.AutomaticSize.XY
			rt.BackgroundTransparency = 1
			rt.Font = Z100.Theme.Tokens.Fonts.Body
			rt.TextSize = 9
			rt.TextColor3 = p.TextSecondary
			rt.RichText = true
			rt.Text = "Reply to <b>" .. Util.EscapeRichText(rAcc.DisplayName) .. "</b>: " .. Util.EscapeRichText(tostring(rplBody))
			rt.ZIndex = rBox.ZIndex + 1
		end

		local stkId = body:match("%[STICKER://(%d+)%]")
		local mediaUrl = body:match("%[MEDIA::(.-)::MEDIA%]")
		if stkId then
			local img = Instance.new("ImageLabel", bubble)
			img.Size = UDim2.new(0, 86, 0, 86)
			img.BackgroundTransparency = 1
			img.Image = "rbxthumb://type=Asset&id=" .. stkId .. "&w=150&h=150"
			img.ScaleType = Enum.ScaleType.Fit
			img.LayoutOrder = 3
			img.ZIndex = bubble.ZIndex + 1
		elseif mediaUrl then
			local mBtn = Instance.new("ImageButton", bubble)
			mBtn.Size = UDim2.new(0, 160, 0, 115)
			mBtn.BackgroundColor3 = p.BgRoot
			mBtn.ScaleType = Enum.ScaleType.Crop
			mBtn.LayoutOrder = 3
			mBtn.ZIndex = bubble.ZIndex + 1
			C.Corner(mBtn, Z100.Theme.Tokens.Radius.XS)
			Util.LoadImageSafe(mBtn, mediaUrl)
			mBtn.MouseButton1Click:Connect(function()
				if not Z100.UI.ScreenGui or Z100.UI.ScreenGui:FindFirstChild("ZaynV100_MediaViewer") then return end
				local v = Instance.new("Frame", Z100.UI.ScreenGui)
				v.Name = "ZaynV100_MediaViewer"; v.Size = UDim2.new(1, 0, 1, 0)
				v.BackgroundColor3 = Color3.fromRGB(0, 0, 0); v.BackgroundTransparency = 0.15; v.Active = true; v.ZIndex = 1700
				local full = Instance.new("ImageLabel", v)
				full.Size = UDim2.new(0.84, 0, 0.84, 0); full.Position = UDim2.new(0.5, 0, 0.5, 0); full.AnchorPoint = Vector2.new(0.5, 0.5)
				full.BackgroundTransparency = 1; full.ScaleType = Enum.ScaleType.Fit; full.ZIndex = 1701
				Util.LoadImageSafe(full, mediaUrl)
				local x = Instance.new("TextButton", v)
				x.Size = UDim2.new(0, 32, 0, 32); x.Position = UDim2.new(1, -20, 0, 26); x.AnchorPoint = Vector2.new(1, 0)
				x.BackgroundTransparency = 1; x.AutoButtonColor = false; x.Font = Z100.Theme.Tokens.Fonts.Heading; x.TextSize = 16
				x.TextColor3 = Color3.fromRGB(255, 255, 255); x.Text = "X"; x.ZIndex = 1702
				x.MouseButton1Click:Connect(function() v:Destroy() end)
			end)
		else
			local msgLbl = Instance.new("TextLabel", bubble)
			msgLbl.AutomaticSize = Enum.AutomaticSize.XY
			msgLbl.BackgroundTransparency = 1
			msgLbl.Font = Z100.Theme.Tokens.Fonts.Body
			msgLbl.TextSize = 11
			msgLbl.TextColor3 = p.TextPrimary
			msgLbl.TextWrapped = true
			msgLbl.RichText = true
			msgLbl.TextXAlignment = Enum.TextXAlignment.Left
			msgLbl.LayoutOrder = 3
			msgLbl.ZIndex = bubble.ZIndex + 1
			local formatted = isSystem and body or formatMentionsRich(Util.EscapeRichText(body), p)
			msgLbl.Text = isEdited and (formatted .. "\n" .. Util.RichFont("(edited)", p.TextMuted, 9)) or formatted
		end

		local rHold = Instance.new("Frame", bubble)
		rHold.Name = "ReactContainer"
		rHold.AutomaticSize = Enum.AutomaticSize.XY
		rHold.BackgroundTransparency = 1
		rHold.LayoutOrder = 4
		rHold.ZIndex = bubble.ZIndex + 1
		C.ListLayout(rHold, 4, Enum.FillDirection.Horizontal)
		if reactions then Z100.Chat.UpdateBubbleReactions(msgId, reactions) end

		-- LIVE DM SENT / SEEN RECEIPT LABEL (Only on my sent DM messages)
		if isMe and isDMMode and not isSystem then
			local partnerSeenTs = tonumber(State.PartnerLastRead[State.ActiveDM]) or 0
			local isSeen = (partnerSeenTs > 0 and (tonumber(ts) or 0) <= partnerSeenTs)

			local stLbl = Instance.new("TextLabel", bubble)
			stLbl.Name = "DMStatusLbl"
			stLbl.Size = UDim2.new(1, 0, 0, 12)
			stLbl.BackgroundTransparency = 1
			stLbl.Font = Z100.Theme.Tokens.Fonts.Title
			stLbl.TextSize = 8
			stLbl.TextXAlignment = Enum.TextXAlignment.Right
			stLbl.TextColor3 = isSeen and p.Success or p.TextMuted
			stLbl.Text = isSeen and "Seen" or "Sent"
			stLbl.LayoutOrder = 5
			stLbl.ZIndex = bubble.ZIndex + 1
		end

		local holding = false
		bubble.InputBegan:Connect(function(inp)
			if isSystem then return end
			if inp.UserInputType == Enum.UserInputType.MouseButton2 then
				Z100.Chat.OpenBubbleMenu(senderName, uidNum, body, msgId, isMe)
			elseif inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
				holding = true
				task.delay(0.45, function()
					if holding and bubble.Parent then
						holding = false
						Z100.Chat.OpenBubbleMenu(senderName, uidNum, body, msgId, isMe)
					end
				end)
			end
		end)
		bubble.InputEnded:Connect(function() holding = false end)

		Z100.Chat.ScrollToBottom(isMe)
	end

	-- ===================================================================== --
	-- [SECTION E : SLASH COMMANDS (INCLUDING /radio, /bcmusic & /stopmusic)]
	-- ===================================================================== --
	function Z100.Chat.ProcessCommand(rawText)
		local cmd, arg = rawText:match("^/(%S+)%s*(.*)$")
		if not cmd then return false end
		cmd = cmd:lower()
		arg = tostring(arg or ""):match("^%s*(.-)%s*$")
		local p = Z100.Theme.Get()

		if cmd == "profile" or cmd == "p" then
			if arg == "" then
				Z100.Router.OpenProfile(Z100.MyUid)
			else
				task.spawn(function()
					local res = Util.ResolveUser(arg)
					if res and res.UserId then Z100.Router.OpenProfile(res.UserId)
					else Z100.UI.ShowToast("Not Found", "No user matches '" .. arg .. "'", p.Danger) end
				end)
			end
			return true
		elseif cmd == "home" then Z100.Router.Navigate("Home"); return true
		elseif cmd == "edit" then Z100.Router.Navigate("ProfileEditor"); return true
		elseif cmd == "stories" or cmd == "story" then Z100.Router.Navigate("Stories"); return true
		elseif cmd == "createstory" then Z100.Router.Navigate("StoryEditor"); return true
		elseif cmd == "music" or cmd == "studio" then Z100.Router.Navigate("MusicStudio"); return true
		elseif cmd == "radio" then Z100.Router.Navigate("BroadcastMusic"); return true
		elseif cmd == "store" or cmd == "shop" then Z100.Router.OpenStore("Decorations"); return true
		elseif cmd == "themes" then Z100.Router.OpenStore("Themes"); return true
		elseif cmd == "settings" then Z100.Router.Navigate("Settings"); return true
		elseif cmd == "admin" then Z100.Router.Navigate("Admin"); return true
		elseif cmd == "inbox" or cmd == "dms" then
			State.ChatSubMode = "DM_Inbox"
			Z100.Router.Navigate("Messages")
			return true
		elseif cmd == "dm" and arg ~= "" then
			task.spawn(function()
				local res = Util.ResolveUser(arg)
				if not res or not res.UserId then
					Z100.UI.ShowToast("Not Found", "User '" .. arg .. "' not found.", p.Danger)
					return
				end
				local ok, why = Backend.CanMessageUser(res.UserId)
				if not ok then Z100.UI.ShowToast("DM Blocked", why, p.Danger); return end
				local key = res.Username:lower()
				State.Cache.DMs[key] = State.Cache.DMs[key] or {}
				State.ChatSubMode = "DM"
				State.ActiveDM = key
				Z100.Router.Navigate("Messages")
			end)
			return true
		elseif cmd == "bcmusic" and arg ~= "" then
			task.spawn(function()
				local ok, msg = Z100.BroadcastMusic.AdminStart(arg, 70)
				Z100.UI.ShowToast(ok and "Server Radio" or "Error", msg, ok and Color3.fromRGB(0, 235, 195) or p.Danger)
			end)
			return true
		elseif cmd == "stopmusic" then
			task.spawn(function()
				local ok, msg = Z100.BroadcastMusic.AdminStop()
				Z100.UI.ShowToast(ok and "Stopped" or "Error", msg, p.Danger)
			end)
			return true
		elseif cmd == "help" then
			Z100.Chat.RenderBubble("ZARA", 0,
				"<b>ZAYN SOCIAL V100.6 COMMANDS:</b>\n" ..
				"/home | /profile [user] | /edit | /stories | /createstory\n" ..
				"/studio | /radio | /store | /themes | /dm [user] | /settings\n" ..
				"/bcmusic [song/url] | /stopmusic (Rs.1500 Radio Pass / Admin)" ..
				(Util.IsAdmin() and "\n<b>Owner:</b> /admin | /lock | /unlock | /broadcast [msg] | /ban [user] | /unban [user]" or ""),
				Util.Now(), "HELP_" .. tostring(os.clock()), false, nil)
			return true
		elseif Util.IsAdmin() then
			if cmd == "lock" then
				DB.PutAsync(Nodes.Locks .. "/" .. State.JobId, true)
				Z100.Chat.SetLockState(true)
				Z100.UI.ShowToast("Locked", "Server chat locked.", p.Danger)
				return true
			elseif cmd == "unlock" then
				DB.DeleteAsync(Nodes.Locks .. "/" .. State.JobId)
				Z100.Chat.SetLockState(false)
				Z100.UI.ShowToast("Unlocked", "Server chat unlocked.", p.Success)
				return true
			elseif cmd == "broadcast" and arg ~= "" then
				DB.PutAsync(Nodes.Broadcasts, { msg = arg, time = Util.Now() })
				Z100.UI.ShowGlobalBanner(arg)
				return true
			elseif cmd == "ban" and arg ~= "" then
				DB.PutAsync(Nodes.Blacklist .. "/Accs/" .. arg:lower(), '"true"')
				Z100.UI.ShowToast("Blacklisted", "@" .. arg .. " permanently restricted.", p.Danger)
				return true
			elseif cmd == "unban" and arg ~= "" then
				task.spawn(function()
					local low = arg:lower()
					local hw = DB.Get(Nodes.Blacklist .. "/Accs/" .. low)
					DB.Delete(Nodes.Blacklist .. "/Accs/" .. low)
					if type(hw) == "string" and hw ~= "" and hw ~= "true" then
						DB.Delete(Nodes.Blacklist .. "/HWs/" .. hw)
					end
					Z100.UI.ShowToast("Unbanned", "@" .. arg .. " removed from blacklist.", p.Success)
				end)
				return true
			end
		end
		return false
	end

	-- Secure Signed [System] Welcome Broadcaster (1 per user per server — anti-spam!)
	function Z100.Chat.SendSecureWelcome()
		local myUid = Z100.MyUid
		local ts = Util.Now()
		local msgId = "SYS_WEL_" .. myUid
		local dispName = (State.Profiles[myUid] and State.Profiles[myUid].displayName) or Z100.Player.DisplayName
		local welcomeText = "Dear " .. tostring(dispName) .. ", Welcome to the Zayn Chat."
		local srvKey = Crypto.ServerSalt .. State.JobId
		local encMsg, sig = Crypto.Encrypt(srvKey, welcomeText)
		local sysKey = Crypto.SignSystemWelcome(State.JobId, myUid, ts)

		local payload = {
			u = Z100.Player.UserId,
			s = "[System]",
			m = encMsg,
			sign = sig,
			t = ts,
			sys = true,
			sysUid = myUid,
			sysKey = sysKey,
		}

		State.SeenMsgIds[msgId] = true
		State.WelcomedUids[myUid] = true
		table.insert(State.Cache.Server, {
			ID = msgId,
			Sender = "[System]",
			UserID = 0,
			Msg = welcomeText,
			Time = ts,
			Edited = false,
			Reactions = {},
		})
		if State.ActiveScreen == "Messages" and State.ChatSubMode == "Server" then
			Z100.Chat.RenderBubble("[System]", 0, welcomeText, ts, msgId, false, nil)
		end
		Z100.UI.ShowToast("[System]", welcomeText, Z100.Theme.Get().Gold, Z100.MyUid)
		DB.PutAsync(Nodes.ServerChat .. "/" .. State.JobId .. "/" .. msgId, payload)
	end

	function Z100.Chat.Send(rawMessage)
		local text = tostring(rawMessage or ""):gsub("^%s+", ""):gsub("%s+$", "")
		if text == "" then return end

		if text:sub(1, 1) == "/" and Z100.Chat.ProcessCommand(text) then
			return
		end

		if State.IsLocked and not Util.IsAdmin() then
			Z100.UI.ShowToast("Locked", "Server chat is locked by Admin.", Z100.Theme.Get().Danger)
			return
		end

		local nowClock = os.clock()
		if nowClock - State.LastSendClock < Z100.Config.Limits.ChatCooldown and not Util.IsAdmin() then
			return
		end
		if #text > Z100.Config.Limits.MessageMax then text = text:sub(1, Z100.Config.Limits.MessageMax) end

		local finalBody = text
		local ts = Util.Now()
		local msgId = State.EditingMsgID or ("M100_" .. tostring(ts) .. "_" .. Util.GenerateKey(6))
		local isEdit = (State.EditingMsgID ~= nil)

		if isEdit then
			finalBody = "[EDT]" .. text
		elseif State.ReplyingTo then
			finalBody = string.format("[RPL::%s::%s::RPL] %s",
				tostring(State.ReplyingTo.Username),
				tostring(State.ReplyingTo.Text),
				text)
		end

		State.LastSendClock = nowClock
		Z100.Chat.CancelActionBar()
		Z100.Chat.ClearMyTyping()

		if State.ChatSubMode == "DM" and State.ActiveDM then
			local partnerLow = State.ActiveDM:lower()
			local acc = Util.GetAccount(partnerLow)
			if acc and acc.UserId > 1 then
				local canDM, why = Backend.CanMessageUser(acc.UserId)
				if not canDM then
					Z100.UI.ShowToast("DM Restricted", why, Z100.Theme.Get().Danger)
					return
				end
			end

			local dmKey = Crypto.GetDMKey(Z100.MyNameLower, partnerLow)
			local encMsg, sig = Crypto.Encrypt(dmKey, finalBody)
			local payload = { u = Z100.Player.UserId, s = Z100.MyName, m = encMsg, sign = sig, t = ts }

			State.SeenMsgIds[msgId] = true
			State.Cache.DMs[partnerLow] = State.Cache.DMs[partnerLow] or {}
			if isEdit then
				for _, item in ipairs(State.Cache.DMs[partnerLow]) do
					if item.ID == msgId then item.Msg = finalBody; item.Edited = true; break end
				end
				if State.ActiveBubbles[msgId] then State.ActiveBubbles[msgId]:Destroy() end
			else
				table.insert(State.Cache.DMs[partnerLow], {
					ID = msgId, Sender = Z100.MyName, UserID = Z100.Player.UserId,
					Msg = finalBody, Time = ts, Edited = false, Reactions = {},
				})
			end

			Z100.Chat.RenderBubble(Z100.MyName, Z100.Player.UserId, finalBody, ts, msgId, isEdit, nil)
			Z100.Chat.SetLastRead(partnerLow, ts)

			DB.PutAsync(Nodes.DMs .. "/" .. Z100.MyNameLower .. "/" .. partnerLow .. "/" .. msgId, payload)
			DB.PutAsync(Nodes.DMs .. "/" .. partnerLow .. "/" .. Z100.MyNameLower .. "/" .. msgId, payload)
			return
		end

		local srvKey = Crypto.ServerSalt .. State.JobId
		local encMsg, sig = Crypto.Encrypt(srvKey, finalBody)
		local payload = { u = Z100.Player.UserId, s = Z100.MyName, m = encMsg, sign = sig, t = ts }

		State.SeenMsgIds[msgId] = true
		if isEdit then
			for _, item in ipairs(State.Cache.Server) do
				if item.ID == msgId then item.Msg = finalBody; item.Edited = true; break end
			end
			if State.ActiveBubbles[msgId] then State.ActiveBubbles[msgId]:Destroy() end
		else
			table.insert(State.Cache.Server, {
				ID = msgId, Sender = Z100.MyName, UserID = Z100.Player.UserId,
				Msg = finalBody, Time = ts, Edited = false, Reactions = {},
			})
		end

		Z100.Chat.RenderBubble(Z100.MyName, Z100.Player.UserId, finalBody, ts, msgId, isEdit, nil)
		DB.PutAsync(Nodes.ServerChat .. "/" .. State.JobId .. "/" .. msgId, payload)
	end

	-- ===================================================================== --
	-- [SECTION F : COMPACT 400x380 MESSAGES SCREEN (200+ STICKERS & TYPING)]
	-- ===================================================================== --
	function Z100.Screens.RenderMessages(host)
		if not host or not host.Parent then return end

		local p = Z100.Theme.Get()
		local subMode = State.ChatSubMode or "Server"
		table.clear(State.ActiveBubbles)
		table.clear(State.ActiveTimeLabels)
		State.InboxRefreshFn = nil
		chatRefs.Scroll = nil
		chatRefs.TextBox = nil
		chatRefs.SendBtn = nil
		chatRefs.ReplyBar = nil
		chatRefs.TypingBar = nil
		chatRefs.TypingLbl = nil
		chatRefs.JumpBtn = nil
		chatRefs.TabBar = nil

		if Z100.UI.HeaderTitle then
			if subMode == "DM" and State.ActiveDM then
				Z100.UI.HeaderTitle.Text = Util.GetAccount(State.ActiveDM).DisplayName
			elseif subMode == "DM_Inbox" then
				Z100.UI.HeaderTitle.Text = "DIRECT MESSAGES"
			elseif subMode == "CloseFriends" then
				Z100.UI.HeaderTitle.Text = "CLOSE FRIENDS"
			else
				Z100.UI.HeaderTitle.Text = "SERVER CHAT"
			end
		end
		if Z100.UI.HeaderSub then
			Z100.UI.HeaderSub.Text = (subMode == "DM" and State.ActiveDM)
				and ("@" .. Util.GetAccount(State.ActiveDM).Username .. " | E2E Encrypted")
				or "Encrypted real-time messaging"
		end

		local root = Instance.new("Frame", host)
		root.Name = "ZaynV100_MessagesRoot"
		root.Size = UDim2.new(1, 0, 1, 0)
		root.BackgroundTransparency = 1
		root.ClipsDescendants = true
		root.ZIndex = 22

		local topWrap = Instance.new("Frame", root)
		topWrap.Size = UDim2.new(1, -16, 0, 34)
		topWrap.Position = UDim2.new(0, 8, 0, 6)
		topWrap.BackgroundTransparency = 1
		topWrap.ZIndex = 24

		local activeTabId = (subMode == "DM") and "DM_Inbox" or subMode
		local unreadDMs = Z100.Chat.GetTotalUnreadDMs()
		chatRefs.TabBar = C.TabBar(topWrap, {
			{ Id = "Server",       Label = "Server" },
			{ Id = "DM_Inbox",     Label = "Inbox", ShowRedDot = (unreadDMs > 0) },
			{ Id = "CloseFriends", Label = "Friends" },
		}, activeTabId, 1, function(tabId)
			State.ChatSubMode = tabId
			if tabId ~= "DM" then State.ActiveDM = nil end
			Z100.Router.Navigate("Messages")
		end)

		local isInputVisible = (subMode == "Server" or (subMode == "DM" and State.ActiveDM ~= nil))
		local topOffset = 46

		if subMode == "DM" and State.ActiveDM then
			local dmBar = Instance.new("Frame", root)
			dmBar.Size = UDim2.new(1, -16, 0, 30)
			dmBar.Position = UDim2.new(0, 8, 0, topOffset)
			dmBar.BackgroundColor3 = p.SurfaceElev
			dmBar.ClipsDescendants = true
			dmBar.ZIndex = 24
			C.Corner(dmBar, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(dmBar, p.Border, 1, 0.45)

			local acc = Util.GetAccount(State.ActiveDM)
			C.Button(dmBar, {
				Size = UDim2.new(0, 58, 0, 22),
				Position = UDim2.new(0, 5, 0.5, -11),
				Variant = "ghost",
				Text = "< Inbox",
				TextSize = 9,
				ZIndex = 25,
				OnClick = function()
					State.ChatSubMode = "DM_Inbox"
					State.ActiveDM = nil
					Z100.Router.Navigate("Messages")
				end,
			})

			local tLbl = Instance.new("TextLabel", dmBar)
			tLbl.Size = UDim2.new(1, -138, 1, 0)
			tLbl.Position = UDim2.new(0, 68, 0, 0)
			tLbl.BackgroundTransparency = 1
			tLbl.Font = Z100.Theme.Tokens.Fonts.Title
			tLbl.TextSize = 10
			tLbl.TextColor3 = p.TextPrimary
			tLbl.TextXAlignment = Enum.TextXAlignment.Left
			tLbl.ClipsDescendants = true
			tLbl.Text = acc.DisplayName .. " (@" .. acc.Username .. ")"
			tLbl.ZIndex = 25
			chatRefs.SubTitleLbl = tLbl

			C.Button(dmBar, {
				Size = UDim2.new(0, 56, 0, 22),
				Position = UDim2.new(1, -60, 0.5, -11),
				Variant = "primary",
				Text = "Profile",
				TextSize = 9,
				ZIndex = 25,
				OnClick = function()
					if acc.UserId > 1 then Z100.Router.OpenProfile(acc.UserId) end
				end,
			})
			topOffset = topOffset + 35
		end

		local searchBoxRef = nil
		if subMode == "DM_Inbox" then
			local sWrap, sBox = C.TextInput(root, {
				Size = UDim2.new(1, -16, 0, 30),
				Placeholder = "Search username or UserId for DM...",
				ZIndex = 24,
			})
			sWrap.Position = UDim2.new(0, 8, 0, topOffset)
			searchBoxRef = sBox
			topOffset = topOffset + 36
		end

		local bottomReserve = isInputVisible and 58 or 8
		local scroll = Instance.new("ScrollingFrame", root)
		scroll.Name = "MessagesScroll"
		scroll.Size = UDim2.new(1, -16, 1, -(topOffset + bottomReserve))
		scroll.Position = UDim2.new(0, 8, 0, topOffset)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 23
		local sLay = C.ListLayout(scroll, 6)
		C.Padding(scroll, 4, 2, 10, 2)
		C.AttachAutoCanvas(scroll, sLay, 22)
		chatRefs.Scroll = scroll

		if subMode == "Server" then
			if #State.Cache.Server == 0 then
				C.EmptyState(scroll, "CHAT", "Server Chat Ready", "Messages are E2E encrypted per server. Type below or @mention!", nil, nil, 1)
			else
				for _, msg in ipairs(State.Cache.Server) do
					Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions)
				end
			end

		elseif subMode == "DM" and State.ActiveDM then
			local partnerLow = State.ActiveDM
			local msgs = State.Cache.DMs[partnerLow] or {}
			if #msgs == 0 then
				C.EmptyState(scroll, "DM", "Start Conversation", "Send a private E2E message to @" .. Util.GetAccount(partnerLow).Username, nil, nil, 1)
			else
				for _, msg in ipairs(msgs) do
					Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions)
				end
			end
			local nowTs = Util.Now()
			Z100.Chat.SetLastRead(partnerLow, nowTs)
			DB.PutAsync(Nodes.ReadReceipts .. "/" .. partnerLow .. "/" .. Z100.MyNameLower, nowTs)
			task.spawn(function()
				local pSeen = DB.Get(Nodes.ReadReceipts .. "/" .. Z100.MyNameLower .. "/" .. partnerLow)
				if tonumber(pSeen) then
					Z100.Chat.UpdateDMSeenStatus(partnerLow, tonumber(pSeen))
				end
			end)

		elseif subMode == "DM_Inbox" then
			local function renderInbox(filterQ)
				if not scroll or not scroll.Parent then return end
				for _, ch in ipairs(scroll:GetChildren()) do
					if not ch:IsA("UIListLayout") and not ch:IsA("UIPadding") then ch:Destroy() end
				end
				local q = tostring(filterQ or ""):gsub("^%s+", ""):gsub("%s+$", "")

				if q ~= "" then
					local shown = {}
					local lowQ = q:lower()
					local ord = 1
					local function addSearchUser(disp, uname, uid)
						local card = Instance.new("Frame", scroll)
						card.Size = UDim2.new(1, 0, 0, 46)
						card.BackgroundColor3 = p.Card
						card.ClipsDescendants = true
						card.LayoutOrder = ord
						card.ZIndex = 24
						C.Corner(card, Z100.Theme.Tokens.Radius.SM)
						C.Stroke(card, p.Border, 1, 0.45)
						ord = ord + 1

						local av = Instance.new("ImageButton", card)
						av.Size = UDim2.new(0, 30, 0, 30)
						av.Position = UDim2.new(0, 8, 0.5, -15)
						av.BackgroundColor3 = p.BgRoot
						av.ScaleType = Enum.ScaleType.Crop
						av.ZIndex = 25
						C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
						Util.LoadAvatarHeadshot(av, uid)
						av.MouseButton1Click:Connect(function() if tonumber(uid) and tonumber(uid) > 1 then Z100.Router.OpenProfile(uid) end end)

						local lbl = Instance.new("TextLabel", card)
						lbl.Size = UDim2.new(1, -144, 1, -4)
						lbl.Position = UDim2.new(0, 44, 0, 2)
						lbl.BackgroundTransparency = 1
						lbl.Font = Z100.Theme.Tokens.Fonts.Body
						lbl.TextSize = 10
						lbl.TextColor3 = p.TextPrimary
						lbl.TextXAlignment = Enum.TextXAlignment.Left
						lbl.ClipsDescendants = true
						lbl.RichText = true
						lbl.ZIndex = 25
						lbl.Text = "<b>" .. Util.EscapeRichText(disp) .. "</b>\n"
							.. Util.RichFont("@" .. uname, p.TextSecondary, 9)

						C.Button(card, {
							Size = UDim2.new(0, 42, 0, 26),
							Position = UDim2.new(1, -96, 0.5, -13),
							Variant = "primary",
							Text = "DM",
							TextSize = 9,
							ZIndex = 25,
							OnClick = function()
								local key = uname:lower()
								Util.RegisterAccount(uname, disp, uid)
								State.Cache.DMs[key] = State.Cache.DMs[key] or {}
								State.ChatSubMode = "DM"
								State.ActiveDM = key
								Z100.Router.Navigate("Messages")
							end,
						})
						C.Button(card, {
							Size = UDim2.new(0, 46, 0, 26),
							Position = UDim2.new(1, -50, 0.5, -13),
							Variant = "secondary",
							Text = "Prof",
							TextSize = 9,
							ZIndex = 25,
							OnClick = function() if tonumber(uid) and tonumber(uid) > 1 then Z100.Router.OpenProfile(uid) end end,
						})
					end

					for _, plr in ipairs(Players:GetPlayers()) do
						if plr ~= Z100.Player and (plr.Name:lower():find(lowQ, 1, true) or plr.DisplayName:lower():find(lowQ, 1, true)) then
							shown[plr.UserId] = true
							addSearchUser(plr.DisplayName, plr.Name, plr.UserId)
						end
					end

					task.spawn(function()
						local res = Util.ResolveUser(q)
						if res and res.UserId and not shown[res.UserId] and res.UserId ~= Z100.Player.UserId and scroll and scroll.Parent then
							addSearchUser(res.DisplayName, res.Username, res.UserId)
						end
					end)
					return
				end

				local rows = {}
				for dmKey, msgs in pairs(State.Cache.DMs) do
					local last = msgs[#msgs]
					table.insert(rows, {
						key = dmKey,
						time = last and last.Time or 0,
						preview = last and last.Msg or "Start chatting...",
						unread = Z100.Chat.GetUnreadCount(dmKey),
					})
				end
				table.sort(rows, function(a, b) return a.time > b.time end)

				if #rows == 0 then
					C.EmptyState(scroll, "DM", "No Conversations Yet", "Search any username above or tap 'DM' on a profile.", nil, nil, 1)
					return
				end

				for idx, r in ipairs(rows) do
					local acc = Util.GetAccount(r.key)
					local card = Instance.new("TextButton", scroll)
					card.Size = UDim2.new(1, 0, 0, 48)
					card.BackgroundColor3 = (r.unread > 0) and p.CardHover or p.Card
					card.AutoButtonColor = false
					card.ClipsDescendants = true
					card.Text = ""
					card.LayoutOrder = idx
					card.ZIndex = 24
					C.Corner(card, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(card, (r.unread > 0) and p.Accent or p.Border, 1.0, (r.unread > 0) and 0.2 or 0.5)

					local av = Instance.new("ImageLabel", card)
					av.Size = UDim2.new(0, 32, 0, 32)
					av.Position = UDim2.new(0, 8, 0.5, -16)
					av.BackgroundColor3 = p.BgRoot
					av.ScaleType = Enum.ScaleType.Crop
					av.ZIndex = 25
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, acc.UserId)

					local lbl = Instance.new("TextLabel", card)
					lbl.Size = UDim2.new(1, -132, 1, -6)
					lbl.Position = UDim2.new(0, 46, 0, 3)
					lbl.BackgroundTransparency = 1
					lbl.Font = Z100.Theme.Tokens.Fonts.Body
					lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary
					lbl.TextXAlignment = Enum.TextXAlignment.Left
					lbl.ClipsDescendants = true
					lbl.RichText = true
					lbl.ZIndex = 25
					lbl.Text = "<b>" .. Util.EscapeRichText(acc.DisplayName) .. "</b> "
						.. Util.RichFont("@" .. acc.Username, p.TextMuted, 9) .. "\n"
						.. Util.RichFont(Util.SanitizePreviewText(r.preview):sub(1, 34), p.TextSecondary, 9)

					if r.unread > 0 then
						local ub = Instance.new("TextLabel", card)
						ub.Size = UDim2.new(0, 42, 0, 18)
						ub.Position = UDim2.new(1, -82, 0.5, -9)
						ub.BackgroundColor3 = Color3.fromRGB(235, 48, 72)
						ub.Font = Z100.Theme.Tokens.Fonts.Heading
						ub.TextSize = 8
						ub.TextColor3 = Color3.fromRGB(255, 255, 255)
						ub.Text = r.unread >= 5 and "5+ New" or (tostring(r.unread) .. " New")
						ub.ZIndex = 26
						C.Corner(ub, Z100.Theme.Tokens.Radius.Pill)
					end

					local pinBtn = Instance.new("TextButton", card)
					pinBtn.Size = UDim2.new(0, 30, 0, 22)
					pinBtn.Position = UDim2.new(1, -34, 0.5, -11)
					pinBtn.BackgroundTransparency = 1
					pinBtn.Font = Z100.Theme.Tokens.Fonts.Heading
					pinBtn.TextSize = 9
					pinBtn.Text = "CF"
					pinBtn.ZIndex = 26
					local function syncPin()
						local isCF = false
						for _, u in ipairs(State.CloseFriends) do if u:lower() == acc.Username:lower() then isCF = true; break end end
						pinBtn.TextColor3 = isCF and Color3.fromRGB(255, 58, 92) or p.TextMuted
					end
					syncPin()
					pinBtn.MouseButton1Click:Connect(function()
						local idxF = nil
						for i, u in ipairs(State.CloseFriends) do if u:lower() == acc.Username:lower() then idxF = i; break end end
						if idxF then table.remove(State.CloseFriends, idxF) else table.insert(State.CloseFriends, acc.Username) end
						Util.WriteLocalJSON(Z100.LocalFiles.CloseFriends, State.CloseFriends)
						syncPin()
					end)

					card.MouseButton1Click:Connect(function()
						State.ChatSubMode = "DM"
						State.ActiveDM = r.key
						Z100.Router.Navigate("Messages")
					end)
				end
			end

			State.InboxRefreshFn = function()
				if searchBoxRef and searchBoxRef.Parent and searchBoxRef.Text == "" then
					renderInbox("")
				end
			end

			renderInbox("")
			if searchBoxRef then
				searchBoxRef:GetPropertyChangedSignal("Text"):Connect(function()
					renderInbox(searchBoxRef.Text)
				end)
			end

		elseif subMode == "CloseFriends" then
			if #State.CloseFriends == 0 then
				C.EmptyState(scroll, "CF", "No Close Friends Yet", "Tap 'CF' on any DM in Inbox to pin Close Friends.", "Open Inbox", function()
					State.ChatSubMode = "DM_Inbox"
					Z100.Router.Navigate("Messages")
				end, 1)
			else
				for idx, uname in ipairs(State.CloseFriends) do
					local acc = Util.GetAccount(uname)
					local card = Instance.new("Frame", scroll)
					card.Size = UDim2.new(1, 0, 0, 46)
					card.BackgroundColor3 = p.Card
					card.ClipsDescendants = true
					card.LayoutOrder = idx
					card.ZIndex = 24
					C.Corner(card, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(card, p.Border, 1, 0.45)

					local av = Instance.new("ImageButton", card)
					av.Size = UDim2.new(0, 30, 0, 30); av.Position = UDim2.new(0, 8, 0.5, -15)
					av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 25
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, acc.UserId)
					av.MouseButton1Click:Connect(function() if acc.UserId > 1 then Z100.Router.OpenProfile(acc.UserId) end end)

					local lbl = Instance.new("TextLabel", card)
					lbl.Size = UDim2.new(1, -138, 1, -4); lbl.Position = UDim2.new(0, 44, 0, 2)
					lbl.BackgroundTransparency = 1; lbl.Font = Z100.Theme.Tokens.Fonts.Body; lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.RichText = true; lbl.ClipsDescendants = true; lbl.ZIndex = 25
					lbl.Text = "<b>" .. Util.EscapeRichText(acc.DisplayName) .. "</b>\n"
						.. Util.RichFont("@" .. acc.Username, p.TextSecondary, 9)

					C.Button(card, {
						Size = UDim2.new(0, 46, 0, 26), Position = UDim2.new(1, -88, 0.5, -13),
						Variant = "primary", Text = "DM", TextSize = 9, ZIndex = 25,
						OnClick = function()
							local key = acc.Username:lower()
							State.Cache.DMs[key] = State.Cache.DMs[key] or {}
							State.ChatSubMode = "DM"
							State.ActiveDM = key
							Z100.Router.Navigate("Messages")
						end,
					})
					C.Button(card, {
						Size = UDim2.new(0, 34, 0, 26), Position = UDim2.new(1, -38, 0.5, -13),
						Variant = "danger", Text = "X", TextSize = 10, ZIndex = 25,
						OnClick = function()
							table.remove(State.CloseFriends, idx)
							Util.WriteLocalJSON(Z100.LocalFiles.CloseFriends, State.CloseFriends)
							Z100.Router.Navigate("Messages")
						end,
					})
				end
			end
		end

		-- COMPOSER BAR, SMART TYPING BAR, REPLY BAR, 200+ STICKERS & IMAGE VAULT
		if isInputVisible then
			local jumpBtn = C.Button(root, {
				Size = UDim2.new(0, 28, 0, 28),
				Position = UDim2.new(1, -38, 1, -92),
				Radius = Z100.Theme.Tokens.Radius.Pill,
				Variant = "primary",
				Text = "v",
				TextSize = 11,
				ZIndex = 34,
				OnClick = function() Z100.Chat.ScrollToBottom(true) end,
			})
			jumpBtn.Visible = false
			chatRefs.JumpBtn = jumpBtn

			-- Live Smart Typing Indicator Bar
			local typBar = Instance.new("Frame", root)
			typBar.Name = "SmartTypingBar"
			typBar.Size = UDim2.new(1, -16, 0, 16)
			typBar.Position = UDim2.new(0, 8, 1, -58)
			typBar.BackgroundTransparency = 1
			typBar.Visible = false
			typBar.ZIndex = 34
			chatRefs.TypingBar = typBar

			local typLbl = Instance.new("TextLabel", typBar)
			typLbl.Size = UDim2.new(1, -6, 1, 0)
			typLbl.Position = UDim2.new(0, 4, 0, 0)
			typLbl.BackgroundTransparency = 1
			typLbl.Font = Z100.Theme.Tokens.Fonts.Title
			typLbl.TextSize = 9
			typLbl.TextColor3 = p.Accent
			typLbl.TextXAlignment = Enum.TextXAlignment.Left
			typLbl.ClipsDescendants = true
			typLbl.Text = ""
			typLbl.ZIndex = 35
			chatRefs.TypingLbl = typLbl

			local repBar = Instance.new("Frame", root)
			repBar.Size = UDim2.new(1, -16, 0, 24)
			repBar.Position = UDim2.new(0, 8, 1, -82)
			repBar.BackgroundColor3 = p.SurfaceElev
			repBar.ClipsDescendants = true
			repBar.Visible = false
			repBar.ZIndex = 35
			C.Corner(repBar, Z100.Theme.Tokens.Radius.XS)
			C.Stroke(repBar, p.Accent, 1, 0.35)
			chatRefs.ReplyBar = repBar

			local repTxt = Instance.new("TextLabel", repBar)
			repTxt.Size = UDim2.new(1, -28, 1, 0); repTxt.Position = UDim2.new(0, 8, 0, 0)
			repTxt.BackgroundTransparency = 1; repTxt.Font = Z100.Theme.Tokens.Fonts.Body; repTxt.TextSize = 9
			repTxt.TextColor3 = p.TextSecondary; repTxt.TextXAlignment = Enum.TextXAlignment.Left; repTxt.RichText = true; repTxt.ClipsDescendants = true; repTxt.ZIndex = 36
			chatRefs.ReplyTxt = repTxt

			local cancelRep = Instance.new("TextButton", repBar)
			cancelRep.Size = UDim2.new(0, 20, 0, 20); cancelRep.Position = UDim2.new(1, -22, 0.5, -10)
			cancelRep.BackgroundTransparency = 1; cancelRep.AutoButtonColor = false; cancelRep.Font = Z100.Theme.Tokens.Fonts.Heading; cancelRep.TextSize = 11
			cancelRep.TextColor3 = p.TextSecondary; cancelRep.Text = "X"; cancelRep.ZIndex = 36
			cancelRep.MouseButton1Click:Connect(Z100.Chat.CancelActionBar)

			-- 200+ Custom Stickers Tray (Lazy-Populated on First Open for 0ms Chat Load!)
			local sTray = Instance.new("Frame", root)
			sTray.Size = UDim2.new(1, -16, 0, 165)
			sTray.Position = UDim2.new(0, 8, 1, -214)
			sTray.BackgroundColor3 = p.Surface
			sTray.ClipsDescendants = true
			sTray.Visible = false
			sTray.ZIndex = 45
			C.Corner(sTray, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(sTray, p.BorderGlow, 1.2, 0.2)
			chatRefs.StickerTray = sTray

			local sSc = Instance.new("ScrollingFrame", sTray)
			sSc.Size = UDim2.new(1, -12, 1, -12); sSc.Position = UDim2.new(0, 6, 0, 6)
			sSc.BackgroundTransparency = 1; sSc.ScrollBarThickness = 3; sSc.ScrollBarImageColor3 = p.Accent; sSc.ZIndex = 46
			local sg = Instance.new("UIGridLayout", sSc)
			sg.CellSize = UDim2.new(0, 46, 0, 46); sg.CellPadding = UDim2.new(0, 6, 0, 6)
			sg.HorizontalAlignment = Enum.HorizontalAlignment.Center
			sg:GetPropertyChangedSignal("AbsoluteContentSize"):Connect(function()
				sSc.CanvasSize = UDim2.new(0, 0, 0, sg.AbsoluteContentSize.Y + 12)
			end)

			local stickersBuilt = false
			local function ensureStickersBuilt()
				if stickersBuilt then return end
				stickersBuilt = true
				for _, stkId in ipairs(Z100.Catalog.Stickers) do
					local sb = Instance.new("ImageButton", sSc)
					sb.BackgroundColor3 = p.SurfaceElev
					sb.BackgroundTransparency = 0.5
					sb.Image = "rbxthumb://type=Asset&id=" .. stkId .. "&w=150&h=150"
					sb.ScaleType = Enum.ScaleType.Fit
					sb.ZIndex = 47
					C.Corner(sb, Z100.Theme.Tokens.Radius.XS)
					sb.MouseButton1Click:Connect(function()
						Z100.Chat.Send("[STICKER://" .. stkId .. "]")
						sTray.Visible = false
					end)
				end
			end

			local vTray = Instance.new("Frame", root)
			vTray.Size = UDim2.new(1, -16, 0, 155)
			vTray.Position = UDim2.new(0, 8, 1, -204)
			vTray.BackgroundColor3 = p.Surface
			vTray.ClipsDescendants = true
			vTray.Visible = false
			vTray.ZIndex = 46
			C.Corner(vTray, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(vTray, p.BorderGlow, 1.2, 0.2)
			chatRefs.VaultTray = vTray

			local _, vUrlBox = C.TextInput(vTray, {
				Size = UDim2.new(1, -76, 0, 28),
				Placeholder = "Paste Image Asset ID or URL...",
				ZIndex = 47,
			})
			vUrlBox.Parent.Position = UDim2.new(0, 6, 0, 6)

			local vSc = Instance.new("ScrollingFrame", vTray)
			vSc.Size = UDim2.new(1, -12, 1, -42); vSc.Position = UDim2.new(0, 6, 0, 38)
			vSc.BackgroundTransparency = 1; vSc.ScrollBarThickness = 2; vSc.ZIndex = 47
			local vg = Instance.new("UIGridLayout", vSc)
			vg.CellSize = UDim2.new(0, 48, 0, 48); vg.CellPadding = UDim2.new(0, 6, 0, 6)

			local function refreshVault()
				for _, ch in ipairs(vSc:GetChildren()) do
					if ch:IsA("ImageButton") or ch:IsA("TextLabel") then ch:Destroy() end
				end
				if #State.Vault == 0 then
					local em = Instance.new("TextLabel", vSc)
					em.Size = UDim2.new(1, 0, 0, 40); em.BackgroundTransparency = 1; em.Font = Z100.Theme.Tokens.Fonts.Body
					em.TextSize = 10; em.TextColor3 = p.TextMuted; em.Text = "Image Vault empty."; em.ZIndex = 48
					return
				end
				for _, imgRef in ipairs(State.Vault) do
					local ib = Instance.new("ImageButton", vSc)
					ib.BackgroundColor3 = p.Card; ib.ScaleType = Enum.ScaleType.Crop; ib.ZIndex = 48
					C.Corner(ib, Z100.Theme.Tokens.Radius.XS)
					Util.LoadImageSafe(ib, imgRef)
					ib.MouseButton1Click:Connect(function()
						Z100.Chat.Send("[MEDIA::" .. imgRef .. "::MEDIA]")
						vTray.Visible = false
					end)
				end
				vSc.CanvasSize = UDim2.new(0, 0, 0, math.ceil(#State.Vault / 5) * 56)
			end

			C.Button(vTray, {
				Size = UDim2.new(0, 62, 0, 28),
				Position = UDim2.new(1, -68, 0, 6),
				Variant = "primary",
				Text = "+ Save",
				TextSize = 9,
				ZIndex = 47,
				OnClick = function()
					local raw = vUrlBox.Text:match("^%s*(.-)%s*$") or ""
					if raw == "" then return end
					vUrlBox.Text = ""
					table.insert(State.Vault, 1, raw)
					Util.WriteLocalJSON(Z100.LocalFiles.Vault, State.Vault)
					refreshVault()
				end,
			})

			local composer = Instance.new("Frame", root)
			composer.Size = UDim2.new(1, -16, 0, 36)
			composer.Position = UDim2.new(0, 8, 1, -42)
			composer.BackgroundColor3 = p.InputBg
			composer.ClipsDescendants = true
			composer.ZIndex = 32
			C.Corner(composer, Z100.Theme.Tokens.Radius.SM)
			C.Stroke(composer, p.Border, 1.1, 0.3)

			local tb = Instance.new("TextBox", composer)
			tb.Size = UDim2.new(1, -122, 1, 0)
			tb.Position = UDim2.new(0, 10, 0, 0)
			tb.BackgroundTransparency = 1
			tb.Font = Z100.Theme.Tokens.Fonts.Body
			tb.TextSize = 11
			tb.TextColor3 = p.TextPrimary
			tb.PlaceholderColor3 = p.TextMuted
			tb.TextXAlignment = Enum.TextXAlignment.Left
			tb.ClearTextOnFocus = false
			tb.Text = ""
			tb.ZIndex = 33
			chatRefs.TextBox = tb

			C.Button(composer, {
				Size = UDim2.new(0, 32, 0, 26),
				Position = UDim2.new(1, -110, 0.5, -13),
				Variant = "ghost",
				Text = "IMG",
				TextSize = 8,
				ZIndex = 33,
				OnClick = function()
					vTray.Visible = not vTray.Visible
					if vTray.Visible then sTray.Visible = false; refreshVault() end
				end,
			})

			C.Button(composer, {
				Size = UDim2.new(0, 32, 0, 26),
				Position = UDim2.new(1, -74, 0.5, -13),
				Variant = "ghost",
				Text = "STK",
				TextSize = 8,
				ZIndex = 33,
				OnClick = function()
					sTray.Visible = not sTray.Visible
					if sTray.Visible then
						vTray.Visible = false
						ensureStickersBuilt()
					end
				end,
			})

			local sendBtn = C.Button(composer, {
				Size = UDim2.new(0, 34, 0, 26),
				Position = UDim2.new(1, -38, 0.5, -13),
				Variant = "primary",
				Text = "Send",
				TextSize = 9,
				ZIndex = 33,
				OnClick = function()
					local txt = tb.Text
					tb.Text = ""
					Z100.Chat.Send(txt)
				end,
			})
			chatRefs.SendBtn = sendBtn

			tb.FocusLost:Connect(function(enterPressed)
				if enterPressed then
					local txt = tb.Text
					tb.Text = ""
					Z100.Chat.Send(txt)
				else
					Z100.Chat.ClearMyTyping()
				end
			end)

			-- Smart Typing Heartbeat for BOTH Server Chat & DMs
			local lastTyp = 0
			tb:GetPropertyChangedSignal("Text"):Connect(function()
				if State.IsLocked and not Util.IsAdmin() then return end
				local now = os.clock()
				if #tb.Text > 0 then
					if now - lastTyp > 2.0 then
						lastTyp = now
						local myDisp = (State.Profiles[Z100.MyUid] and State.Profiles[Z100.MyUid].displayName) or Z100.Player.DisplayName
						if State.ChatSubMode == "DM" and State.ActiveDM then
							DB.PutAsync(Nodes.DMs .. "/" .. State.ActiveDM .. "/" .. Z100.MyNameLower .. "/_typ", {
								s = myDisp,
								t = Util.Now(),
							})
						elseif State.ChatSubMode == "Server" then
							DB.PutAsync(Nodes.ServerChat .. "/" .. State.JobId .. "/_typ/" .. Z100.MyNameLower, {
								s = myDisp,
								t = Util.Now(),
							})
						end
					end
				else
					Z100.Chat.ClearMyTyping()
				end
			end)

			Z100.Chat.SetLockState(State.IsLocked)
			Z100.Chat.UpdateTypingIndicator()
			Z100.Chat.ScrollToBottom(true)
		end
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 14 / 15 : PAID STORE (RS.300 / RS.799 / RS.1500) & NOTIFICATIONS
-- ========================================================================= --

do
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend

	local storeRenderSeq = 0
	local notifsRenderSeq = 0

	-- ===================================================================== --
	-- [SECTION A : REAL DISCORD PAYMENT VERIFICATION MODAL (400px FIT)]
	-- ===================================================================== --
	function Z100.UI.OpenPurchaseModal(itemType, itemId, itemName, priceINR)
		local p = Z100.Theme.Get()
		local cfg = State.StoreConfig
		local discordHandle = tostring(cfg.discordContact or Z100.Config.Store.DiscordContact)
		local discordSrv = tostring(cfg.discordServer or Z100.Config.Store.DiscordServer)
		local finalPrice = math.max(1, math.floor(tonumber(priceINR) or 300))
		local isBroadcast = (itemType == "broadcast_music" or itemType == "music_studio")

		local modal = C.OpenModal({
			Name = "ZaynV100_PurchaseModal",
			Title = "VERIFY PURCHASE - Rs." .. tostring(finalPrice),
			Width = 340,
			AccentColor = isBroadcast and Color3.fromRGB(0, 235, 195) or p.Gold,
		})
		if not modal then return end

		local infoCard = C.Card(modal.Body, {
			LayoutOrder = 1,
			BackgroundColor3 = p.SurfaceElev,
			PadY = 8,
			PadX = 10,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local infoLbl = Instance.new("TextLabel", infoCard)
		infoLbl.Size = UDim2.new(1, 0, 0, 0)
		infoLbl.AutomaticSize = Enum.AutomaticSize.Y
		infoLbl.BackgroundTransparency = 1
		infoLbl.Font = Z100.Theme.Tokens.Fonts.Body
		infoLbl.TextSize = 10
		infoLbl.TextColor3 = p.TextPrimary
		infoLbl.TextXAlignment = Enum.TextXAlignment.Left
		infoLbl.TextWrapped = true
		infoLbl.RichText = true
		infoLbl.ZIndex = infoCard.ZIndex + 1
		infoLbl.Text = "<b>Item:</b> " .. Util.EscapeRichText(tostring(itemName)) .. " (<b>Rs." .. tostring(finalPrice) .. " ONE-TIME</b>)\n"
			.. "<b>Account:</b> @" .. Util.EscapeRichText(Z100.MyName) .. " (UID: " .. Z100.MyUid .. ")\n"
			.. "<b>Owner Discord:</b> " .. Util.RichFont("@" .. discordHandle, p.Gold, 10) .. " (" .. Util.EscapeRichText(discordSrv) .. ")\n\n"
			.. Util.RichFont("1. Contact owner on Discord & complete payment.\n2. Submit your Discord username below.\n3. Admin verifies & unlocks permanently.", p.TextSecondary, 9)

		C.Button(modal.Body, {
			Height = 30,
			Variant = "discord",
			Text = "Copy Discord (@" .. discordHandle .. ")",
			TextSize = 10,
			LayoutOrder = 2,
			ZIndex = modal.Body.ZIndex + 1,
			OnClick = function()
				local copyTarget = (type(cfg.discordURL) == "string" and cfg.discordURL ~= "") and cfg.discordURL or discordHandle
				Util.CopyText(copyTarget)
				Z100.UI.ShowToast("Discord Copied", "Contact @" .. discordHandle .. " on Discord to verify Rs." .. finalPrice .. " payment.", Color3.fromRGB(88, 101, 242))
			end,
		})

		local _, discBox = C.TextInput(modal.Body, {
			Placeholder = "Your Discord Username (required)...",
			LayoutOrder = 3,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local _, noteBox = C.TextInput(modal.Body, {
			Placeholder = "Optional payment note / reference...",
			LayoutOrder = 4,
			ZIndex = modal.Body.ZIndex + 1,
		})

		local busy = false
		local subBtn
		subBtn = C.Button(modal.Body, {
			Height = 34,
			Variant = "success",
			Text = "SUBMIT VERIFICATION TICKET",
			TextSize = 10,
			LayoutOrder = 5,
			ZIndex = modal.Body.ZIndex + 1,
			OnClick = function()
				if busy then return end
				local dUser = discBox.Text:match("^%s*(.-)%s*$") or ""
				if dUser == "" then
					Z100.UI.ShowToast("Discord Required", "Enter your Discord username first.", p.Danger)
					return
				end
				busy = true
				subBtn.Text = "Submitting..."
				task.spawn(function()
					local ok, res = Backend.SubmitPurchaseTicket(itemType, itemId, itemName, finalPrice, dUser, noteBox.Text)
					busy = false
					if ok then
						modal.Close()
						Z100.UI.ShowToast("Ticket Logged (" .. tostring(res) .. ")",
							"PENDING VERIFICATION. Contact @" .. discordHandle .. " on Discord.",
							p.Gold)
						if State.ActiveScreen == "PremiumStore" then
							Z100.Router.OpenStore(State.StoreTab)
						end
					else
						if subBtn and subBtn.Parent then subBtn.Text = "SUBMIT VERIFICATION TICKET" end
						Z100.UI.ShowToast("Failed", tostring(res), p.Danger)
					end
				end)
			end,
		})
	end

	-- ===================================================================== --
	-- [SECTION B : MY PURCHASE TICKETS STATUS LIST]
	-- ===================================================================== --
	local function renderMyTicketsCard(parent, tickets, order)
		local p = Z100.Theme.Get()
		local card = C.Card(parent, {
			Name = "MyPurchaseTickets",
			LayoutOrder = order,
			ZIndex = 24,
		})
		C.SectionHeader(card, "My Verification Tickets (" .. tostring(#tickets) .. ")", "Live Admin verification status", 1)

		if #tickets == 0 then
			local em = Instance.new("TextLabel", card)
			em.Size = UDim2.new(1, 0, 0, 20)
			em.BackgroundTransparency = 1
			em.Font = Z100.Theme.Tokens.Fonts.Body
			em.TextSize = 10
			em.TextColor3 = p.TextMuted
			em.TextXAlignment = Enum.TextXAlignment.Left
			em.Text = "No purchase verification tickets submitted yet."
			em.LayoutOrder = 2
			em.ZIndex = 25
			return card
		end

		for idx, tk in ipairs(tickets) do
			if idx > 8 then break end
			local st = tostring(tk.status or "pending_verification")
			local stLbl, stCol = "PENDING", p.Warning
			if st == "approved" then
				stLbl, stCol = "APPROVED", p.Success
			elseif st == "rejected" then
				stLbl, stCol = "REJECTED", p.Danger
			end

			local row = Instance.new("Frame", card)
			row.Size = UDim2.new(1, 0, 0, 42)
			row.BackgroundColor3 = p.SurfaceElev
			row.ClipsDescendants = true
			row.LayoutOrder = idx + 1
			row.ZIndex = 25
			C.Corner(row, Z100.Theme.Tokens.Radius.SM)

			local lbl = Instance.new("TextLabel", row)
			lbl.Size = UDim2.new(1, -12, 1, -4)
			lbl.Position = UDim2.new(0, 6, 0, 2)
			lbl.BackgroundTransparency = 1
			lbl.Font = Z100.Theme.Tokens.Fonts.Body
			lbl.TextSize = 9
			lbl.TextColor3 = p.TextPrimary
			lbl.TextXAlignment = Enum.TextXAlignment.Left
			lbl.TextWrapped = true
			lbl.RichText = true
			lbl.ZIndex = 26
			lbl.Text = "<b>" .. Util.EscapeRichText(tostring(tk.itemName or tk.itemId)) .. " (Rs." .. tostring(tk.priceINR or 300) .. ")</b> - "
				.. "<b>" .. Util.RichFont(stLbl, stCol, 9) .. "</b>\n"
				.. Util.RichFont("Discord: " .. tostring(tk.discordUser or "N/A") .. " | " .. Util.TimeAgo(tk.createdAt), p.TextMuted, 9)
		end
		return card
	end

	-- ===================================================================== --
	-- [SECTION C : COMPACT 400x380 PAID STORE (RS.300 / RS.799 / RS.1500)]
	-- ===================================================================== --
	function Z100.Screens.RenderStore(host, tabOverride)
		if not host or not host.Parent then return end

		if type(tabOverride) == "string" and tabOverride ~= "" then
			State.StoreTab = tabOverride
		end
		local activeTab = State.StoreTab or "Decorations"

		storeRenderSeq = storeRenderSeq + 1
		local mySeq = storeRenderSeq
		local p = Z100.Theme.Get()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "ZAYN VIP STORE" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Decor Rs.300 | VIP Bundle Rs.799 | Radio Rs.1500" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_StoreScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Gold
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local skel = C.LoadingSkeleton(scroll, 4, 58, 1)

		task.spawn(function()
			Backend.FetchStoreConfig()
			Backend.FetchEntitlements(Z100.MyUid, true)
			local prof = Backend.FetchProfile(Z100.MyUid, true)
			local myTickets = Backend.FetchMyPurchaseTickets()

			if storeRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end
			if not prof then return end

			local hasBundle = Backend.HasCosmeticsBundle(Z100.MyUid)
			local hasBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
			local bundlePrice = Backend.GetBundlePrice()
			local broadcastPrice = Backend.GetBroadcastPassPrice()
			local discordHandle = tostring(State.StoreConfig.discordContact or Z100.Config.Store.DiscordContact)

			-- 1. STORE TOP TAB BAR
			C.TabBar(scroll, {
				{ Id = "Decorations", Label = "Decor",                       Color = p.Accent,                    ActiveText = p.AccentText },
				{ Id = "Themes",      Label = "Themes",                      Color = p.Info,                      ActiveText = Color3.fromRGB(10, 14, 22) },
				{ Id = "Bundle",      Label = "VIP Rs." .. bundlePrice,      Color = p.Gold,                      ActiveText = p.GoldDark },
				{ Id = "MusicPass",   Label = "Radio Rs." .. broadcastPrice, Color = Color3.fromRGB(0, 225, 185), ActiveText = Color3.fromRGB(8, 16, 18) },
			}, activeTab, 1, function(newTab)
				State.StoreTab = newTab
				Z100.Router.OpenStore(newTab)
			end)

			-- 2. INTERACTIVE LIVE ANIMATED PREVIEW STAGE
			local pvStage, pvGrad, pvAvWrap, pvImg, pvName, pvSub, pvResetBtn
			local function updateLivePreview()
				if not pvStage or not pvStage.Parent then return end
				local tId = State.PreviewTheme or prof.theme or "default_base"
				local dId = State.PreviewDecoration or prof.decoration or "none"
				local tObj = Z100.Catalog.ResolveProfileTheme(tId)
				local dObj = Z100.Catalog.DecorationMap[dId]

				pvStage.BackgroundColor3 = tObj.bg1
				pvGrad.Color = ColorSequence.new(tObj.bg1, tObj.bg2)
				Z100.Anim.ApplyFullProfileEffects(pvStage, pvGrad, tObj, tObj.id ~= "default_base")
				Util.LoadAvatarHeadshot(pvImg, Z100.MyUid, prof.customAvatar)
				Z100.Anim.ApplyAvatarDecoration(pvAvWrap, dId, false)

				pvName.Text = prof.displayName or Z100.Player.DisplayName
				if tObj.id ~= "default_base" then
					Z100.Anim.ApplyGradientText(pvName, tObj.accent, tObj.accent2)
				else
					local oldG = pvName:FindFirstChild("V100TextGrad")
					if oldG then oldG:Destroy() end
					pvName.TextColor3 = tObj.textColor
				end

				local isPreviewing = (State.PreviewTheme ~= nil) or (State.PreviewDecoration ~= nil)
				pvSub.TextColor3 = tObj.subText
				pvSub.Text = string.format("%s\nDecor: %s | Theme: %s",
					isPreviewing and "LIVE PREVIEW MODE" or "ACTIVE EQUIPPED LOOK",
					dObj and dObj.name or "None",
					tObj.name)
				pvResetBtn.Visible = isPreviewing
			end

			if activeTab == "Decorations" or activeTab == "Themes" or activeTab == "Bundle" then
				pvStage = Instance.new("Frame", scroll)
				pvStage.Name = "StoreLivePreview"
				pvStage.Size = UDim2.new(1, 0, 0, 86)
				pvStage.BackgroundColor3 = p.Card
				pvStage.BorderSizePixel = 0
				pvStage.ClipsDescendants = true
				pvStage.LayoutOrder = 2
				pvStage.ZIndex = 24
				C.Corner(pvStage, Z100.Theme.Tokens.Radius.MD)

				pvGrad = Instance.new("UIGradient", pvStage)
				pvGrad.Rotation = 135

				pvAvWrap = Instance.new("Frame", pvStage)
				pvAvWrap.Size = UDim2.new(0, 52, 0, 52)
				pvAvWrap.Position = UDim2.new(0, 12, 0.5, -26)
				pvAvWrap.BackgroundColor3 = p.BgRoot
				pvAvWrap.ZIndex = 28
				C.Corner(pvAvWrap, Z100.Theme.Tokens.Radius.Pill)

				pvImg = Instance.new("ImageLabel", pvAvWrap)
				pvImg.Size = UDim2.new(1, -4, 1, -4)
				pvImg.Position = UDim2.new(0.5, 0, 0.5, 0)
				pvImg.AnchorPoint = Vector2.new(0.5, 0.5)
				pvImg.BackgroundTransparency = 1
				pvImg.ScaleType = Enum.ScaleType.Crop
				pvImg.ZIndex = 29
				C.Corner(pvImg, Z100.Theme.Tokens.Radius.Pill)

				pvName = Instance.new("TextLabel", pvStage)
				pvName.Size = UDim2.new(1, -134, 0, 20)
				pvName.Position = UDim2.new(0, 76, 0, 14)
				pvName.BackgroundTransparency = 1
				pvName.Font = Z100.Theme.Tokens.Fonts.Heading
				pvName.TextSize = 14
				pvName.TextXAlignment = Enum.TextXAlignment.Left
				pvName.ClipsDescendants = true
				pvName.ZIndex = 28

				pvSub = Instance.new("TextLabel", pvStage)
				pvSub.Size = UDim2.new(1, -86, 0, 32)
				pvSub.Position = UDim2.new(0, 76, 0, 36)
				pvSub.BackgroundTransparency = 1
				pvSub.Font = Z100.Theme.Tokens.Fonts.Body
				pvSub.TextSize = 9
				pvSub.TextXAlignment = Enum.TextXAlignment.Left
				pvSub.TextWrapped = true
				pvSub.ZIndex = 28

				pvResetBtn = C.Button(pvStage, {
					Size = UDim2.new(0, 48, 0, 22),
					Position = UDim2.new(1, -56, 0, 8),
					Variant = "danger",
					Text = "Reset",
					TextSize = 9,
					ZIndex = 30,
					OnClick = function()
						State.PreviewDecoration = nil
						State.PreviewTheme = nil
						updateLivePreview()
					end,
				})
				pvResetBtn.Visible = false
				updateLivePreview()
			end

			-- ============================================================= --
			-- TAB 1: LUXURY VIP AVATAR DECORATIONS (16 ITEMS — Rs.300 EACH)
			-- ============================================================= --
			if activeTab == "Decorations" then
				local bar = C.Card(scroll, {
					LayoutOrder = 3,
					FixedHeight = true,
					Size = UDim2.new(1, 0, 0, 34),
					StrokeColor = p.Accent,
					Padding = false,
					UseList = false,
					ZIndex = 24,
				})
				local bLbl = Instance.new("TextLabel", bar)
				bLbl.Size = UDim2.new(1, -86, 1, 0); bLbl.Position = UDim2.new(0, 10, 0, 0)
				bLbl.BackgroundTransparency = 1; bLbl.Font = Z100.Theme.Tokens.Fonts.Title; bLbl.TextSize = 9
				bLbl.TextColor3 = p.TextPrimary; bLbl.TextXAlignment = Enum.TextXAlignment.Left; bLbl.ClipsDescendants = true; bLbl.ZIndex = 25
				bLbl.Text = hasBundle
					and ("Rs." .. bundlePrice .. " VIP Bundle Active - All 16 Decors Unlocked!")
					or ("All 16 VIP Decors: Rs.300 each or Rs." .. bundlePrice .. " Full Bundle")

				if prof.decoration and prof.decoration ~= "none" then
					C.Button(bar, {
						Size = UDim2.new(0, 72, 0, 24),
						Position = UDim2.new(1, -78, 0.5, -12),
						Variant = "danger",
						Text = "Unequip",
						TextSize = 9,
						ZIndex = 25,
						OnClick = function()
							task.spawn(function()
								Backend.SaveMyProfile({ decoration = "none" })
								State.PreviewDecoration = nil
								Z100.Router.OpenStore("Decorations")
							end)
						end,
					})
				end

				local ord = 4
				for _, dItem in ipairs(Z100.Catalog.Decorations) do
					local owned = Backend.OwnsDecoration(Z100.MyUid, dItem.id)
					if Backend.IsDecorationEnabled(dItem.id) or owned then
						local price = Backend.GetDecorationPrice(dItem.id)
						local equipped = (prof.decoration == dItem.id)

						local card = Instance.new("Frame", scroll)
						card.Size = UDim2.new(1, 0, 0, 64)
						card.BackgroundColor3 = p.Card
						card.BorderSizePixel = 0
						card.ClipsDescendants = true
						card.LayoutOrder = ord
						card.ZIndex = 24
						C.Corner(card, Z100.Theme.Tokens.Radius.SM)
						C.Stroke(card, equipped and p.Success or (owned and dItem.accent or p.Border), equipped and 1.5 or 1.0, 0.25)

						local sw = Instance.new("Frame", card)
						sw.Size = UDim2.new(0, 38, 0, 38); sw.Position = UDim2.new(0, 8, 0.5, -19)
						sw.BackgroundColor3 = p.BgRoot; sw.ZIndex = 25
						C.Corner(sw, Z100.Theme.Tokens.Radius.Pill)
						local swSt = C.Stroke(sw, Color3.fromRGB(255, 255, 255), 2.0, 0)
						Instance.new("UIGradient", swSt).Color = ColorSequence.new(dItem.accent, dItem.secondary)

						local swImg = Instance.new("ImageLabel", sw)
						swImg.Size = UDim2.new(1, -4, 1, -4); swImg.Position = UDim2.new(0.5, 0, 0.5, 0)
						swImg.AnchorPoint = Vector2.new(0.5, 0.5); swImg.BackgroundTransparency = 1; swImg.ScaleType = Enum.ScaleType.Crop; swImg.ZIndex = 26
						C.Corner(swImg, Z100.Theme.Tokens.Radius.Pill)
						Util.LoadAvatarHeadshot(swImg, Z100.MyUid, prof.customAvatar)

						local txt = Instance.new("TextLabel", card)
						txt.Size = UDim2.new(1, -178, 1, -6); txt.Position = UDim2.new(0, 54, 0, 3)
						txt.BackgroundTransparency = 1; txt.Font = Z100.Theme.Tokens.Fonts.Body; txt.TextSize = 10
						txt.TextColor3 = p.TextPrimary; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.TextWrapped = true; txt.ClipsDescendants = true; txt.RichText = true; txt.ZIndex = 25
						local statusTag = owned and Util.RichFont("OWNED", p.Success, 9) or Util.RichFont("Rs." .. price .. " | " .. tostring(dItem.tag or "VIP"), p.Gold, 9)
						txt.Text = "<b>" .. Util.EscapeRichText(dItem.name) .. "</b>\n" .. statusTag .. "\n" .. Util.RichFont(dItem.description:sub(1, 44), p.TextSecondary, 9)

						C.Button(card, {
							Size = UDim2.new(0, 48, 0, 26),
							Position = UDim2.new(1, -118, 0.5, -13),
							Variant = "secondary",
							Text = "Try",
							TextSize = 9,
							ZIndex = 26,
							OnClick = function()
								State.PreviewDecoration = dItem.id
								updateLivePreview()
								scroll.CanvasPosition = Vector2.new(0, 0)
							end,
						})

						if owned then
							C.Button(card, {
								Size = UDim2.new(0, 62, 0, 26),
								Position = UDim2.new(1, -66, 0.5, -13),
								Variant = equipped and "success" or "primary",
								Text = equipped and "Off" or "Equip",
								TextSize = 9,
								ZIndex = 26,
								OnClick = function()
									task.spawn(function()
										local ok, msg = Backend.SaveMyProfile({ decoration = equipped and "none" or dItem.id })
										State.PreviewDecoration = nil
										Z100.UI.ShowToast(ok and "Updated" or "Locked", ok and (equipped and "Decoration unequipped." or (dItem.name .. " equipped!")) or msg, dItem.accent)
										Z100.Router.OpenStore("Decorations")
									end)
								end,
							})
						else
							C.Button(card, {
								Size = UDim2.new(0, 62, 0, 26),
								Position = UDim2.new(1, -66, 0.5, -13),
								Variant = "gold",
								Text = "Rs." .. tostring(price),
								TextSize = 9,
								ZIndex = 26,
								OnClick = function()
									Z100.UI.OpenPurchaseModal("decoration", dItem.id, dItem.name .. " (VIP Decor)", price)
								end,
							})
						end
						ord = ord + 1
					end
				end

			-- ============================================================= --
			-- TAB 2: PROFILE THEMES (15 FULL THEMES — Rs.300 EACH)
			-- ============================================================= --
			elseif activeTab == "Themes" then
				local bar = C.Card(scroll, {
					LayoutOrder = 3,
					FixedHeight = true,
					Size = UDim2.new(1, 0, 0, 34),
					StrokeColor = p.Info,
					Padding = false,
					UseList = false,
					ZIndex = 24,
				})
				local bLbl = Instance.new("TextLabel", bar)
				bLbl.Size = UDim2.new(1, -86, 1, 0); bLbl.Position = UDim2.new(0, 10, 0, 0)
				bLbl.BackgroundTransparency = 1; bLbl.Font = Z100.Theme.Tokens.Fonts.Title; bLbl.TextSize = 9
				bLbl.TextColor3 = p.TextPrimary; bLbl.TextXAlignment = Enum.TextXAlignment.Left; bLbl.ClipsDescendants = true; bLbl.ZIndex = 25
				bLbl.Text = hasBundle
					and ("Rs." .. bundlePrice .. " VIP Bundle Active - All 15 Themes Unlocked!")
					or ("All 15 Themes: Rs.300 each or Rs." .. bundlePrice .. " Full Bundle")

				if prof.theme and prof.theme ~= "default_base" then
					C.Button(bar, {
						Size = UDim2.new(0, 72, 0, 24),
						Position = UDim2.new(1, -78, 0.5, -12),
						Variant = "danger",
						Text = "Reset Base",
						TextSize = 9,
						ZIndex = 25,
						OnClick = function()
							task.spawn(function()
								Backend.SaveMyProfile({ theme = "default_base" })
								State.PreviewTheme = nil
								Z100.Router.OpenStore("Themes")
							end)
						end,
					})
				end

				local ord = 4
				for _, tItem in ipairs(Z100.Catalog.ProfileThemes) do
					local owned = Backend.OwnsTheme(Z100.MyUid, tItem.id)
					if Backend.IsThemeEnabled(tItem.id) or owned then
						local price = Backend.GetThemePrice(tItem.id)
						local equipped = (prof.theme == tItem.id)

						local card = Instance.new("Frame", scroll)
						card.Size = UDim2.new(1, 0, 0, 64)
						card.BackgroundColor3 = tItem.bg1
						card.BorderSizePixel = 0
						card.ClipsDescendants = true
						card.LayoutOrder = ord
						card.ZIndex = 24
						C.Corner(card, Z100.Theme.Tokens.Radius.SM)
						local tg = Instance.new("UIGradient", card)
						tg.Rotation = 135; tg.Color = ColorSequence.new(tItem.bg1, tItem.bg2)
						C.Stroke(card, equipped and p.Success or tItem.border1, equipped and 1.5 or 1.0, 0.2)

						local txt = Instance.new("TextLabel", card)
						txt.Size = UDim2.new(1, -134, 1, -6); txt.Position = UDim2.new(0, 10, 0, 3)
						txt.BackgroundTransparency = 1; txt.Font = Z100.Theme.Tokens.Fonts.Body; txt.TextSize = 10
						txt.TextColor3 = tItem.textColor; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.TextWrapped = true; txt.ClipsDescendants = true; txt.RichText = true; txt.ZIndex = 25
						local statusTag = owned and Util.RichFont("OWNED", p.Success, 9) or Util.RichFont("Rs." .. price .. " | LOCKED", p.Gold, 9)
						txt.Text = "<b>" .. Util.EscapeRichText(tItem.name) .. "</b>\n" .. statusTag .. "\n" .. Util.RichFont(tItem.description:sub(1, 46), tItem.subText, 9)

						C.Button(card, {
							Size = UDim2.new(0, 48, 0, 26),
							Position = UDim2.new(1, -118, 0.5, -13),
							Variant = "secondary",
							Text = "Try",
							TextSize = 9,
							ZIndex = 26,
							OnClick = function()
								State.PreviewTheme = tItem.id
								updateLivePreview()
								scroll.CanvasPosition = Vector2.new(0, 0)
							end,
						})

						if owned then
							C.Button(card, {
								Size = UDim2.new(0, 62, 0, 26),
								Position = UDim2.new(1, -66, 0.5, -13),
								BackgroundColor3 = equipped and p.Success or tItem.buttonBg,
								TextColor3 = equipped and Color3.fromRGB(8, 20, 16) or tItem.buttonText,
								Text = equipped and "Off" or "Equip",
								TextSize = 9,
								ZIndex = 26,
								OnClick = function()
									task.spawn(function()
										local ok, msg = Backend.SaveMyProfile({ theme = equipped and "default_base" or tItem.id })
										State.PreviewTheme = nil
										Z100.UI.ShowToast(ok and "Updated" or "Locked", ok and (equipped and "Reset to Standard theme." or (tItem.name .. " equipped!")) or msg, tItem.accent)
										Z100.Router.OpenStore("Themes")
									end)
								end,
							})
						else
							C.Button(card, {
								Size = UDim2.new(0, 62, 0, 26),
								Position = UDim2.new(1, -66, 0.5, -13),
								Variant = "gold",
								Text = "Rs." .. tostring(price),
								TextSize = 9,
								ZIndex = 26,
								OnClick = function()
									Z100.UI.OpenPurchaseModal("theme", tItem.id, tItem.name .. " (Theme)", price)
								end,
							})
						end
						ord = ord + 1
					end
				end

			-- ============================================================= --
			-- TAB 3: ZAYN VIP COSMETICS BUNDLE (Rs.799 ONE-TIME PACKAGE)
			-- ============================================================= --
			elseif activeTab == "Bundle" then
				local card = C.Card(scroll, {
					LayoutOrder = 3,
					BackgroundColor3 = p.IsLight and Color3.fromRGB(255, 248, 232) or Color3.fromRGB(18, 14, 9),
					StrokeColor = p.Gold,
					StrokeThickness = 1.5,
					HAlign = Enum.HorizontalAlignment.Center,
					PadY = 12,
					PadX = 12,
					ListGap = 8,
					ZIndex = 24,
				})

				local pill = Instance.new("TextLabel", card)
				pill.Size = UDim2.new(0, 195, 0, 22)
				pill.BackgroundColor3 = hasBundle and p.Success or p.Gold
				pill.Font = Z100.Theme.Tokens.Fonts.Heading
				pill.TextSize = 9
				pill.TextColor3 = p.GoldDark
				pill.Text = hasBundle and "ACTIVATED ON ACCOUNT" or ("Rs." .. tostring(bundlePrice) .. " ONE-TIME VIP BUNDLE")
				pill.LayoutOrder = 1
				pill.ZIndex = 25
				C.Corner(pill, Z100.Theme.Tokens.Radius.Pill)

				local title = Instance.new("TextLabel", card)
				title.Size = UDim2.new(1, 0, 0, 22); title.BackgroundTransparency = 1
				title.Font = Z100.Theme.Tokens.Fonts.Heading; title.TextSize = 15
				title.Text = "ZAYN VIP COSMETICS BUNDLE"; title.LayoutOrder = 2; title.ZIndex = 25
				if p.IsLight then
					title.TextColor3 = Color3.fromRGB(180, 118, 8)
				else
					Z100.Anim.ApplyGradientText(title, Color3.fromRGB(255, 228, 100), Color3.fromRGB(255, 148, 30))
				end

				local desc = Instance.new("TextLabel", card)
				desc.Size = UDim2.new(1, 0, 0, 0); desc.AutomaticSize = Enum.AutomaticSize.Y
				desc.BackgroundTransparency = 1; desc.Font = Z100.Theme.Tokens.Fonts.Body; desc.TextSize = 10
				desc.TextColor3 = p.IsLight and Color3.fromRGB(78, 58, 26) or Color3.fromRGB(246, 238, 220)
				desc.TextWrapped = true; desc.TextXAlignment = Enum.TextXAlignment.Left; desc.RichText = true
				desc.LayoutOrder = 3; desc.ZIndex = 25
				desc.Text = string.format(
					"<b>Complete VIP Cosmetics Bundle (Rs.%d ONE-TIME):</b>\n" ..
					"- All <b>16 Luxury VIP Avatar Decorations</b> (Rs.300 each individually)\n" ..
					"- All <b>15 Animated Profile Theme Packs</b> (Rs.300 each individually)\n" ..
					"- Permanent <b>VIP</b> & <b>ELITE</b> Badges\n" ..
					"- Permanently saved across all servers",
					bundlePrice
				)

				local btnRow = Instance.new("Frame", card)
				btnRow.Size = UDim2.new(1, 0, 0, 32); btnRow.BackgroundTransparency = 1; btnRow.LayoutOrder = 4; btnRow.ZIndex = 25

				C.Button(btnRow, {
					Size = UDim2.new(0.56, -3, 1, 0),
					Variant = hasBundle and "success" or "gold",
					Text = hasBundle and "BUNDLE OWNED" or ("BUY - Rs." .. tostring(bundlePrice)),
					TextSize = 10,
					ZIndex = 26,
					OnClick = function()
						if hasBundle then Z100.Router.OpenStore("Decorations")
						else Z100.UI.OpenPurchaseModal("cosmetics_bundle", "zayn_vip_bundle_799", "ZAYN VIP Cosmetics Bundle", bundlePrice) end
					end,
				})

				C.Button(btnRow, {
					Size = UDim2.new(0.44, -3, 1, 0),
					Position = UDim2.new(0.56, 6, 0, 0),
					Variant = "discord",
					Text = "Discord",
					TextSize = 10,
					ZIndex = 26,
					OnClick = function()
						Util.CopyText(discordHandle)
						Z100.UI.ShowToast("Discord Copied", "Contact @" .. discordHandle .. " on Discord.", Color3.fromRGB(88, 101, 242))
					end,
				})

				renderMyTicketsCard(scroll, myTickets, 4)

			-- ============================================================= --
			-- TAB 4: SERVER BROADCAST MUSIC PASS (Rs.1500 ONE-TIME)
			-- ============================================================= --
			elseif activeTab == "MusicPass" then
				local card = C.Card(scroll, {
					LayoutOrder = 2,
					BackgroundColor3 = p.IsLight and Color3.fromRGB(232, 248, 246) or Color3.fromRGB(10, 16, 26),
					StrokeColor = Color3.fromRGB(0, 232, 192),
					StrokeThickness = 1.5,
					HAlign = Enum.HorizontalAlignment.Center,
					PadY = 12,
					PadX = 12,
					ListGap = 8,
					ZIndex = 24,
				})

				local pill = Instance.new("TextLabel", card)
				pill.Size = UDim2.new(0, 195, 0, 22)
				pill.BackgroundColor3 = hasBroadcast and p.Success or Color3.fromRGB(0, 228, 190)
				pill.Font = Z100.Theme.Tokens.Fonts.Heading
				pill.TextSize = 9
				pill.TextColor3 = Color3.fromRGB(8, 16, 20)
				pill.Text = hasBroadcast and "BROADCAST PASS UNLOCKED" or ("RADIO PASS - Rs." .. tostring(broadcastPrice))
				pill.LayoutOrder = 1
				pill.ZIndex = 25
				C.Corner(pill, Z100.Theme.Tokens.Radius.Pill)

				local title = Instance.new("TextLabel", card)
				title.Size = UDim2.new(1, 0, 0, 22); title.BackgroundTransparency = 1
				title.Font = Z100.Theme.Tokens.Fonts.Heading; title.TextSize = 15
				title.Text = "SERVER BROADCAST MUSIC PASS"; title.LayoutOrder = 2; title.ZIndex = 25
				if p.IsLight then
					title.TextColor3 = Color3.fromRGB(0, 148, 122)
				else
					Z100.Anim.ApplyGradientText(title, Color3.fromRGB(0, 245, 198), Color3.fromRGB(72, 188, 255))
				end

				local desc = Instance.new("TextLabel", card)
				desc.Size = UDim2.new(1, 0, 0, 0); desc.AutomaticSize = Enum.AutomaticSize.Y
				desc.BackgroundTransparency = 1; desc.Font = Z100.Theme.Tokens.Fonts.Body; desc.TextSize = 10
				desc.TextColor3 = p.IsLight and Color3.fromRGB(32, 68, 72) or Color3.fromRGB(220, 242, 248)
				desc.TextWrapped = true; desc.TextXAlignment = Enum.TextXAlignment.Left; desc.RichText = true
				desc.LayoutOrder = 3; desc.ZIndex = 25
				desc.Text = string.format(
					"<b>Same-Server Zero-Drift Broadcast Pass (Rs.%d ONE-TIME):</b>\n" ..
					"- Broadcast any YouTube song live to ALL script users in your server\n" ..
					"- Zero-Drift exact-second sync (everyone hears the exact same line)\n" ..
					"- Unlock Live DJ Deck + /bcmusic & /stopmusic commands\n" ..
					"- Permanent <b>RADIO</b> Profile Badge\n" ..
					"- <i>Note: Listening to Music Studio & Story Music is 100%% FREE!</i>",
					broadcastPrice
				)

				local btnRow = Instance.new("Frame", card)
				btnRow.Size = UDim2.new(1, 0, 0, 32); btnRow.BackgroundTransparency = 1; btnRow.LayoutOrder = 4; btnRow.ZIndex = 25

				C.Button(btnRow, {
					Size = UDim2.new(0.56, -3, 1, 0),
					BackgroundColor3 = Color3.fromRGB(0, 212, 168),
					TextColor3 = Color3.fromRGB(8, 18, 18),
					Text = hasBroadcast and "OPEN RADIO" or ("BUY - Rs." .. tostring(broadcastPrice)),
					TextSize = 10,
					ZIndex = 26,
					OnClick = function()
						if hasBroadcast then Z100.Router.Navigate("BroadcastMusic")
						else Z100.UI.OpenPurchaseModal("broadcast_music", "zayn_broadcast_pass_1500", "ZAYN Server Broadcast Music Pass", broadcastPrice) end
					end,
				})

				C.Button(btnRow, {
					Size = UDim2.new(0.44, -3, 1, 0),
					Position = UDim2.new(0.56, 6, 0, 0),
					Variant = "discord",
					Text = "Discord",
					TextSize = 10,
					ZIndex = 26,
					OnClick = function()
						Util.CopyText(discordHandle)
						Z100.UI.ShowToast("Discord Copied", "Contact @" .. discordHandle .. " on Discord.", Color3.fromRGB(88, 101, 242))
					end,
				})

				renderMyTicketsCard(scroll, myTickets, 3)
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION D : COMPACT 400x380 NOTIFICATIONS CENTER SCREEN]
	-- ===================================================================== --
	function Z100.Screens.RenderNotifications(host)
		if not host or not host.Parent then return end

		notifsRenderSeq = notifsRenderSeq + 1
		local mySeq = notifsRenderSeq
		local p = Z100.Theme.Get()

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "NOTIFICATIONS" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Followers, stories, messages & store alerts" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_NotifsScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 8, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 24)

		local skel = C.LoadingSkeleton(scroll, 4, 48, 1)

		task.spawn(function()
			local notifs = Backend.FetchMyNotifs(true)
			local reqs = Backend.FetchMyRequests()

			if notifsRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
			if skel and skel.Parent then skel:Destroy() end

			local topBar = Instance.new("Frame", scroll)
			topBar.Size = UDim2.new(1, 0, 0, 30)
			topBar.BackgroundTransparency = 1
			topBar.LayoutOrder = 1
			topBar.ZIndex = 24

			C.Button(topBar, {
				Size = UDim2.new(0.55, -3, 1, 0),
				Variant = "primary",
				Text = "Mark All Read",
				TextSize = 10,
				ZIndex = 25,
				OnClick = function()
					Backend.MarkAllNotifsRead()
					Z100.Router.Navigate("Notifications")
				end,
			})
			C.Button(topBar, {
				Size = UDim2.new(0.45, -3, 1, 0),
				Position = UDim2.new(0.55, 6, 0, 0),
				Variant = "secondary",
				Text = "Refresh",
				TextSize = 10,
				ZIndex = 25,
				OnClick = function() Z100.Router.Navigate("Notifications") end,
			})

			local ord = 2

			local reqList = {}
			for rUid, rData in pairs(reqs) do
				if type(rData) == "table" then
					table.insert(reqList, {
						uid = tostring(rUid),
						username = tostring(rData.username or "User"),
						displayName = tostring(rData.displayName or rData.username or "User"),
						time = tonumber(rData.time) or 0,
					})
				end
			end
			table.sort(reqList, function(a, b) return a.time > b.time end)

			if #reqList > 0 then
				local reqCard = C.Card(scroll, {
					LayoutOrder = ord,
					StrokeColor = p.Accent,
					ZIndex = 24,
				})
				ord = ord + 1
				C.SectionHeader(reqCard, "Pending Follow Requests (" .. tostring(#reqList) .. ")", nil, 1)

				for idx, r in ipairs(reqList) do
					local row = Instance.new("Frame", reqCard)
					row.Size = UDim2.new(1, 0, 0, 42)
					row.BackgroundColor3 = p.SurfaceElev
					row.ClipsDescendants = true
					row.LayoutOrder = idx + 1
					row.ZIndex = 25
					C.Corner(row, Z100.Theme.Tokens.Radius.SM)

					local av = Instance.new("ImageButton", row)
					av.Size = UDim2.new(0, 28, 0, 28); av.Position = UDim2.new(0, 7, 0.5, -14)
					av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 26
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, r.uid)
					av.MouseButton1Click:Connect(function() Z100.Router.OpenProfile(r.uid) end)

					local lbl = Instance.new("TextLabel", row)
					lbl.Size = UDim2.new(1, -132, 1, -4); lbl.Position = UDim2.new(0, 42, 0, 2)
					lbl.BackgroundTransparency = 1; lbl.Font = Z100.Theme.Tokens.Fonts.Title; lbl.TextSize = 10
					lbl.TextColor3 = p.TextPrimary; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.ClipsDescendants = true; lbl.RichText = true; lbl.ZIndex = 26
					lbl.Text = Util.EscapeRichText(r.displayName) .. "\n"
						.. Util.RichFont("@" .. r.username .. " | " .. Util.TimeAgo(r.time), p.TextMuted, 9)

					C.Button(row, {
						Size = UDim2.new(0, 52, 0, 24), Position = UDim2.new(1, -84, 0.5, -12),
						Variant = "success", Text = "Accept", TextSize = 9, ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								Backend.AcceptFollowRequest(r.uid)
								Z100.Router.Navigate("Notifications")
							end)
						end,
					})
					C.Button(row, {
						Size = UDim2.new(0, 24, 0, 24), Position = UDim2.new(1, -28, 0.5, -12),
						Variant = "danger", Text = "X", TextSize = 9, ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								Backend.DeclineFollowRequest(r.uid)
								Z100.Router.Navigate("Notifications")
							end)
						end,
					})
				end
			end

			if #notifs == 0 then
				C.EmptyState(scroll, "OK", "All Caught Up", "You have no notifications right now.", nil, nil, ord)
			else
				for idx, item in ipairs(notifs) do
					local unread = (item.read ~= true)
					local card = Instance.new("TextButton", scroll)
					card.Size = UDim2.new(1, 0, 0, 50)
					card.BackgroundColor3 = unread and p.CardHover or p.Card
					card.AutoButtonColor = false
					card.ClipsDescendants = true
					card.Text = ""
					card.LayoutOrder = ord + idx
					card.ZIndex = 24
					C.Corner(card, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(card, unread and p.Accent or p.Border, 1.0, unread and 0.2 or 0.55)

					local av = Instance.new("ImageLabel", card)
					av.Size = UDim2.new(0, 30, 0, 30); av.Position = UDim2.new(0, 8, 0.5, -15)
					av.BackgroundColor3 = p.BgRoot; av.ScaleType = Enum.ScaleType.Crop; av.ZIndex = 25
					C.Corner(av, Z100.Theme.Tokens.Radius.Pill)
					Util.LoadAvatarHeadshot(av, item.fromUid)

					local txt = Instance.new("TextLabel", card)
					txt.Size = UDim2.new(1, -50, 1, -6); txt.Position = UDim2.new(0, 44, 0, 3)
					txt.BackgroundTransparency = 1; txt.Font = Z100.Theme.Tokens.Fonts.Body; txt.TextSize = 10
					txt.TextColor3 = p.TextPrimary; txt.TextXAlignment = Enum.TextXAlignment.Left; txt.TextWrapped = true; txt.ClipsDescendants = true; txt.RichText = true; txt.ZIndex = 25
					txt.Text = "<b>" .. Util.EscapeRichText(tostring(item.title)) .. "</b> "
						.. Util.RichFont("| " .. Util.TimeAgo(item.timestamp), p.TextMuted, 9) .. "\n"
						.. Util.RichFont(tostring(item.message):sub(1, 64), p.TextSecondary, 9)

					card.MouseButton1Click:Connect(function()
						if unread and item.id then
							Backend.MarkNotifRead(item.id)
						end
						if item.type == "purchase_approved" then
							Z100.Router.OpenStore("Decorations")
						elseif item.fromUid and tonumber(item.fromUid) and tonumber(item.fromUid) > 1 then
							Z100.Router.OpenProfile(item.fromUid)
						end
					end)
				end
			end
		end)
	end
end
-- ========================================================================= --
--  ZAYN SOCIAL V100.6 — TITANGUARD OMNI-SYNC EDITION (ALL DEVICES & EXECUTORS)
--  PART 15 / 15 : 7-THEME SETTINGS, ADMIN, ROUTER, LIVE SYNC & AUTO RP BOOT
-- ========================================================================= --

do
	local Players = Z100.Services.Players
	local C = Z100.Components
	local State = Z100.State
	local Util = Z100.Util
	local Backend = Z100.Backend
	local Crypto = Z100.Crypto
	local DB = Z100.DB
	local Nodes = Z100.Nodes
	local ENV = (type(getgenv) == "function" and pcall(getgenv) and getgenv()) or _G

	local adminRenderSeq = 0
	Z100.Admin.SelectedUser = nil

	-- ===================================================================== --
	-- [SECTION A : COMPACT 400x380 SETTINGS & 7 UI THEMES (INC. PEARL WHITE)]
	-- ===================================================================== --
	function Z100.Screens.RenderSettings(host)
		if not host or not host.Parent then return end

		local p = Z100.Theme.Get()
		local prefs = State.Prefs

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "THEMES & SETTINGS" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "7 UI Themes (Pearl White), FX & audio" end

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_SettingsScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Accent
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		local hasBundle = Backend.HasCosmeticsBundle(Z100.MyUid)
		local hasBroadcast = Backend.HasBroadcastMusicPass(Z100.MyUid)
		local bundlePrice = Backend.GetBundlePrice()
		local broadcastPrice = Backend.GetBroadcastPassPrice()

		-- 1. 7 PREMIUM UI THEMES PICKER CARD (INCLUDING PEARL WHITE)
		local themeCard = C.Card(scroll, {
			Name = "SettingsUIThemes",
			LayoutOrder = 1,
			StrokeColor = p.BorderGlow,
			ZIndex = 24,
		})
		C.SectionHeader(themeCard, "UI Theme Studio (7 Themes)", "Instant live color & glow switch", 1)

		local tGridWrap = Instance.new("Frame", themeCard)
		tGridWrap.Size = UDim2.new(1, 0, 0, 114)
		tGridWrap.BackgroundTransparency = 1
		tGridWrap.LayoutOrder = 2
		tGridWrap.ZIndex = 25

		local tGrid = Instance.new("UIGridLayout", tGridWrap)
		tGrid.CellSize = UDim2.new(0.333, -4, 0, 34)
		tGrid.CellPadding = UDim2.new(0, 5, 0, 5)
		tGrid.HorizontalAlignment = Enum.HorizontalAlignment.Center
		tGrid.SortOrder = Enum.SortOrder.LayoutOrder

		for idx, tKey in ipairs(Z100.Theme.Order) do
			local pal = Z100.Theme.Palettes[tKey]
			if pal then
				local isAct = (prefs.UITheme == tKey)
				local btn = Instance.new("TextButton", tGridWrap)
				btn.BackgroundColor3 = pal.BgGradB
				btn.AutoButtonColor = false
				btn.ClipsDescendants = true
				btn.Font = Z100.Theme.Tokens.Fonts.Title
				btn.TextSize = 9
				btn.TextColor3 = pal.TextPrimary
				btn.Text = (isAct and "[ON] " or "") .. pal.Name
				btn.LayoutOrder = idx
				btn.ZIndex = 26
				C.Corner(btn, Z100.Theme.Tokens.Radius.XS)
				C.Stroke(btn, isAct and pal.BorderGlow or pal.Border, isAct and 1.6 or 1.0, isAct and 0 or 0.35)

				local g = Instance.new("UIGradient", btn)
				g.Rotation = 135
				g.Color = ColorSequence.new(pal.BgGradA, pal.BgGradB)

				btn.MouseButton1Click:Connect(function()
					prefs.UITheme = tKey
					Util.SavePrefs()
					Z100.UI.ApplyDesignTheme()
					Z100.UI.ShowToast("UI Theme Applied", pal.Name .. " is now active!", pal.Accent)
					Z100.Router.Navigate("Settings", nil, true)
				end)
			end
		end

		-- 2. ANIMATIONS, FX & PERFORMANCE CARD
		local appCard = C.Card(scroll, { Name = "SettingsAppearance", LayoutOrder = 2, ZIndex = 24 })
		C.SectionHeader(appCard, "Animations, FX & Scale", "Profile particles, rings & FPS mode", 1)

		C.ToggleRow(appCard, "Profile Particles & Light Sweep", "Floating orbs, sparkles & shimmer FX", prefs.ParticlesEnabled, 2, function(v)
			prefs.ParticlesEnabled = v
			if v then prefs.AntiLagMode = false end
			Util.SavePrefs()
		end)

		local intensities = { "High", "Medium", "Low" }
		local iIdx = 1
		for i, v in ipairs(intensities) do if v == prefs.AnimIntensity then iIdx = i; break end end
		local intBtn
		intBtn = C.Button(appCard, {
			Variant = "secondary",
			Text = "FX Intensity: " .. tostring(prefs.AnimIntensity) .. " (Tap to cycle)",
			TextSize = 10,
			LayoutOrder = 3,
			ZIndex = 25,
			OnClick = function()
				iIdx = (iIdx % #intensities) + 1
				prefs.AnimIntensity = intensities[iIdx]
				if prefs.AnimIntensity ~= "Low" then prefs.AntiLagMode = false end
				Util.SavePrefs()
				intBtn.Text = "FX Intensity: " .. tostring(prefs.AnimIntensity) .. " (Tap to cycle)"
			end,
		})

		C.ToggleRow(appCard, "Anti-Lag Mode (Low-End Devices)", "Disables extra particles for max FPS", prefs.AntiLagMode, 4, function(v)
			prefs.AntiLagMode = v
			if v then
				prefs.ReduceMotion = true
				prefs.ParticlesEnabled = false
				prefs.AnimIntensity = "Low"
			else
				prefs.ReduceMotion = false
				prefs.ParticlesEnabled = true
				prefs.AnimIntensity = "High"
			end
			Util.SavePrefs()
			Z100.Router.Navigate("Settings", nil, true)
		end)

		local scales = { 0.9, 1.0, 1.1 }
		local scIdx = 2
		for i, v in ipairs(scales) do if math.abs(v - (prefs.UIScale or 1.0)) < 0.04 then scIdx = i; break end end
		local scBtn
		scBtn = C.Button(appCard, {
			Variant = "ghost",
			Text = "UI Scale: " .. tostring(math.floor((prefs.UIScale or 1.0) * 100)) .. "% (Tap to cycle)",
			TextSize = 10,
			LayoutOrder = 5,
			ZIndex = 25,
			OnClick = function()
				scIdx = (scIdx % #scales) + 1
				prefs.UIScale = scales[scIdx]
				Util.SavePrefs()
				scBtn.Text = "UI Scale: " .. tostring(math.floor(prefs.UIScale * 100)) .. "% (Tap to cycle)"
				Z100.UI.NotifyResponsive()
			end,
		})

		-- 3. NOTIFICATIONS CARD
		local notifCard = C.Card(scroll, { Name = "SettingsNotifs", LayoutOrder = 3, ZIndex = 24 })
		C.SectionHeader(notifCard, "Notification Preferences", "Control live toast popups", 1)

		C.ToggleRow(notifCard, "Message Notifications", "Alerts for Server & DM messages", prefs.NotifyMessages, 2, function(v)
			prefs.NotifyMessages = v; Util.SavePrefs()
		end)
		C.ToggleRow(notifCard, "Follow & Request Alerts", "Alerts for new followers & requests", prefs.NotifyFollows, 3, function(v)
			prefs.NotifyFollows = v; Util.SavePrefs()
		end)
		C.ToggleRow(notifCard, "Story Reactions & Replies", "Alerts for story interactions", prefs.NotifyStories, 4, function(v)
			prefs.NotifyStories = v; Util.SavePrefs()
		end)

		-- 4. AUDIO & SERVER RADIO CARD
		local audCard = C.Card(scroll, { Name = "SettingsAudio", LayoutOrder = 4, ZIndex = 24 })
		C.SectionHeader(audCard, "Audio & Server Radio", "Control MP3, Story & Same-Server Radio", 1)

		local vols = { 0.35, 0.7, 1.0 }
		local vIdx = 2
		for i, v in ipairs(vols) do if math.abs(v - (prefs.MusicVolume or 0.7)) < 0.1 then vIdx = i; break end end
		local volBtn
		volBtn = C.Button(audCard, {
			Variant = "ghost",
			Text = "Default Music Volume: " .. tostring(math.floor((prefs.MusicVolume or 0.7) * 100)) .. "% (Tap)",
			TextSize = 10,
			LayoutOrder = 2,
			ZIndex = 25,
			OnClick = function()
				vIdx = (vIdx % #vols) + 1
				prefs.MusicVolume = vols[vIdx]
				Util.SavePrefs()
				volBtn.Text = "Default Music Volume: " .. tostring(math.floor(prefs.MusicVolume * 100)) .. "% (Tap)"
				if Z100.Music.ActiveSound and Z100.Music.ActiveSound.Parent then
					Z100.Music.ActiveSound.Volume = prefs.MusicVolume
				end
			end,
		})

		C.ToggleRow(audCard, "Server Radio Auto-Sync", "Hear synced music in this server", prefs.BroadcastMusicEnabled, 3, function(v)
			prefs.BroadcastMusicEnabled = v; Util.SavePrefs()
			if not v then Z100.BroadcastMusic.StopLocal() end
		end)
		C.ToggleRow(audCard, "Story Audio Autoplay", "Play attached music when viewing stories", prefs.StoryAudioEnabled, 4, function(v)
			prefs.StoryAudioEnabled = v; Util.SavePrefs()
		end)
		C.ToggleRow(audCard, "Mute All App Audio", "Silence Music Studio, Stories & Radio", prefs.MuteAllAudio, 5, function(v)
			prefs.MuteAllAudio = v; Util.SavePrefs()
			if v then Z100.Music.StopAudio() end
		end)

		-- 5. ACCOUNT, OWNERSHIP & ADMIN ACCESS CARD
		local accCard = C.Card(scroll, { Name = "SettingsAccount", LayoutOrder = 5, ZIndex = 24 })
		C.SectionHeader(accCard, "Account & Ownership", "Executor: " .. tostring(Z100.Exec.Name), 1)

		local statusLbl = Instance.new("TextLabel", accCard)
		statusLbl.Size = UDim2.new(1, 0, 0, 0)
		statusLbl.AutomaticSize = Enum.AutomaticSize.Y
		statusLbl.BackgroundTransparency = 1
		statusLbl.Font = Z100.Theme.Tokens.Fonts.Body
		statusLbl.TextSize = 10
		statusLbl.TextColor3 = p.TextPrimary
		statusLbl.TextXAlignment = Enum.TextXAlignment.Left
		statusLbl.TextWrapped = true
		statusLbl.RichText = true
		statusLbl.LayoutOrder = 2
		statusLbl.ZIndex = 25
		statusLbl.Text = "<b>Account:</b> @" .. Util.EscapeRichText(Z100.MyName) .. " (UID: " .. Z100.MyUid .. ")\n"
			.. "<b>Rs." .. tostring(bundlePrice) .. " VIP Bundle:</b> " .. (hasBundle and ("<b>" .. Util.RichFont("OWNED", p.Success, 10) .. "</b>") or Util.RichFont("LOCKED", p.Danger, 10)) .. "\n"
			.. "<b>Rs." .. tostring(broadcastPrice) .. " Radio Pass:</b> " .. (hasBroadcast and ("<b>" .. Util.RichFont("OWNED", p.Success, 10) .. "</b>") or Util.RichFont("LOCKED", p.Danger, 10)) .. "\n"
			.. "<b>Music Studio & Story Audio:</b> <b>" .. Util.RichFont("FREE", p.Success, 10) .. "</b>"

		C.Button(accCard, {
			Variant = "primary",
			Text = "Open Profile Editor & Privacy",
			TextSize = 10,
			LayoutOrder = 3,
			ZIndex = 25,
			OnClick = function() Z100.Router.Navigate("ProfileEditor") end,
		})

		C.Button(accCard, {
			Variant = "discord",
			Text = "Copy Support Discord (@" .. tostring(State.StoreConfig.discordContact) .. ")",
			TextSize = 10,
			LayoutOrder = 4,
			ZIndex = 25,
			OnClick = function()
				Util.CopyText(State.StoreConfig.discordContact)
				Z100.UI.ShowToast("Copied", "Support Discord @" .. tostring(State.StoreConfig.discordContact) .. " copied.", Color3.fromRGB(88, 101, 242))
			end,
		})

		if Util.IsAdmin() then
			C.Button(accCard, {
				Variant = "danger",
				Text = "OPEN OWNER ADMIN PANEL",
				TextSize = 10,
				LayoutOrder = 5,
				ZIndex = 25,
				OnClick = function() Z100.Router.Navigate("Admin") end,
			})
		end
	end

	-- ===================================================================== --
	-- [SECTION B : SECURE OWNER-ONLY ADMIN CONTROL PANEL (4 TABS, ZERO □ BOX)]
	-- ===================================================================== --
	function Z100.Screens.RenderAdmin(host, tabOverride)
		if not host or not host.Parent then return end

		local p = Z100.Theme.Get()
		if not Util.IsAdmin() then
			Z100.Security.LogViolation("ADMIN_PANEL_ATTEMPT", "Unauthorized user tried opening V100 Admin Panel")
			C.ErrorState(host, "ACCESS DENIED - Authorized Owner UID required.", function()
				Z100.Router.Navigate("Home", nil, true)
			end, 1)
			return
		end

		if type(tabOverride) == "string" and tabOverride ~= "" then
			State.AdminTab = tabOverride
		end
		local activeTab = State.AdminTab or "Tickets"

		if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "ADMIN PANEL" end
		if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "Owner Dashboard | @" .. Z100.MyName end

		adminRenderSeq = adminRenderSeq + 1
		local mySeq = adminRenderSeq

		local scroll = Instance.new("ScrollingFrame", host)
		scroll.Name = "ZaynV100_AdminScroll"
		scroll.Size = UDim2.new(1, 0, 1, 0)
		scroll.BackgroundTransparency = 1
		scroll.BorderSizePixel = 0
		scroll.ScrollBarThickness = 3
		scroll.ScrollBarImageColor3 = p.Danger
		scroll.ElasticBehavior = Enum.ElasticBehavior.WhenScrollable
		scroll.ZIndex = 22

		local list = C.ListLayout(scroll, 10, Enum.FillDirection.Vertical, Enum.HorizontalAlignment.Center)
		C.Padding(scroll, 8, 10, 18, 10)
		C.AttachAutoCanvas(scroll, list, 26)

		C.TabBar(scroll, {
			{ Id = "Tickets",    Label = "Tickets", Color = p.Gold,                       ActiveText = p.GoldDark },
			{ Id = "Users",      Label = "Users",   Color = p.Accent,                     ActiveText = p.AccentText },
			{ Id = "Store",      Label = "Store",   Color = Color3.fromRGB(0, 220, 185),  ActiveText = Color3.fromRGB(8, 16, 18) },
			{ Id = "Moderation", Label = "Mod",     Color = p.Danger,                     ActiveText = Color3.fromRGB(255, 255, 255) },
		}, activeTab, 1, function(newTab)
			State.AdminTab = newTab
			Z100.Router.Navigate("Admin", newTab, true)
		end)

		local skel = C.LoadingSkeleton(scroll, 3, 58, 2)

		task.spawn(function()
			-- TAB 1: PURCHASE VERIFICATION TICKETS
			if activeTab == "Tickets" then
				local tickets = Backend.AdminFetchPurchaseTickets()
				if adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				local pending = 0
				for _, tk in ipairs(tickets) do if tostring(tk.status) == "pending_verification" then pending = pending + 1 end end

				local box = C.Card(scroll, { LayoutOrder = 2, StrokeColor = p.Gold, ZIndex = 24 })
				C.SectionHeader(box, "Purchase Tickets (" .. pending .. " Pending)", "Approve to permanently unlock", 1)

				if #tickets == 0 then
					C.EmptyState(box, "TKT", "No Tickets Yet", "Submitted Rs.300, Rs.799 & Rs.1500 tickets appear here.", nil, nil, 2)
					return
				end

				for idx, tk in ipairs(tickets) do
					if idx > 25 then break end
					local st = tostring(tk.status or "pending_verification")
					local isPend = (st == "pending_verification")

					local card = Instance.new("Frame", box)
					card.Size = UDim2.new(1, 0, 0, isPend and 84 or 52)
					card.BackgroundColor3 = p.SurfaceElev
					card.ClipsDescendants = true
					card.LayoutOrder = idx + 1
					card.ZIndex = 25
					C.Corner(card, Z100.Theme.Tokens.Radius.SM)
					C.Stroke(card, isPend and p.Gold or (st == "approved" and p.Success or p.Danger), 1.0, 0.3)

					local info = Instance.new("TextLabel", card)
					info.Size = UDim2.new(1, -12, 0, 44); info.Position = UDim2.new(0, 6, 0, 3)
					info.BackgroundTransparency = 1; info.Font = Z100.Theme.Tokens.Fonts.Body; info.TextSize = 9
					info.TextColor3 = p.TextPrimary; info.TextXAlignment = Enum.TextXAlignment.Left; info.TextWrapped = true; info.RichText = true; info.ZIndex = 26
					info.Text = "<b>@" .. Util.EscapeRichText(tostring(tk.username)) .. "</b> - "
						.. "<b>" .. Util.RichFont("Rs." .. tostring(tk.priceINR or 300) .. " " .. tostring(tk.itemName or tk.itemId), p.Gold, 9) .. "</b>\n"
						.. "Discord: <b>" .. Util.EscapeRichText(tostring(tk.discordUser or "N/A")) .. "</b> | " .. st:upper() .. " | " .. Util.TimeAgo(tk.createdAt)

					if isPend then
						local bRow = Instance.new("Frame", card)
						bRow.Size = UDim2.new(1, -12, 0, 26); bRow.Position = UDim2.new(0, 6, 1, -30); bRow.BackgroundTransparency = 1; bRow.ZIndex = 26

						C.Button(bRow, {
							Size = UDim2.new(0.56, -2, 1, 0), Variant = "success", Text = "APPROVE", TextSize = 9, ZIndex = 27,
							OnClick = function()
								task.spawn(function()
									local ok, msg = Backend.AdminVerifyTicket(tk, true)
									Z100.UI.ShowToast(ok and "Verified" or "Error", msg, p.Success)
									Z100.Router.Navigate("Admin", "Tickets", true)
								end)
							end,
						})
						C.Button(bRow, {
							Size = UDim2.new(0.44, -2, 1, 0), Position = UDim2.new(0.56, 4, 0, 0), Variant = "danger", Text = "REJECT", TextSize = 9, ZIndex = 27,
							OnClick = function()
								task.spawn(function()
									local _, msg = Backend.AdminVerifyTicket(tk, false)
									Z100.UI.ShowToast("Rejected", msg, p.Danger)
									Z100.Router.Navigate("Admin", "Tickets", true)
								end)
							end,
						})
					end
				end

			-- TAB 2: USERS, OWNERSHIP INSPECTOR & GRANTS
			elseif activeTab == "Users" then
				local regUsers = Backend.AdminFetchUsersList()
				local sel = Z100.Admin.SelectedUser
				local selEnt = sel and Backend.FetchEntitlements(sel.uid, true) or nil

				if adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				local sCard = C.Card(scroll, { LayoutOrder = 2, StrokeColor = p.Accent, ZIndex = 24 })
				C.SectionHeader(sCard, "Inspect User (Username or UID)", nil, 1)

				local sRow = Instance.new("Frame", sCard)
				sRow.Size = UDim2.new(1, 0, 0, 32); sRow.BackgroundTransparency = 1; sRow.LayoutOrder = 2; sRow.ZIndex = 25
				local _, qBox = C.TextInput(sRow, { Size = UDim2.new(1, -72, 1, 0), Placeholder = "Username or UserId...", Text = sel and sel.username or "", ZIndex = 26 })
				C.Button(sRow, {
					Size = UDim2.new(0, 66, 1, 0), Position = UDim2.new(1, -66, 0, 0), Variant = "primary", Text = "Inspect", TextSize = 10, ZIndex = 26,
					OnClick = function()
						local q = qBox.Text:match("^%s*(.-)%s*$") or ""
						if q == "" then return end
						task.spawn(function()
							local res = Util.ResolveUser(q)
							if res and res.UserId then
								Z100.Admin.SelectedUser = { uid = tostring(res.UserId), username = res.Username, displayName = res.DisplayName }
								Z100.Router.Navigate("Admin", "Users", true)
							else
								Z100.UI.ShowToast("Not Found", "Could not resolve '" .. q .. "'", p.Danger)
							end
						end)
					end,
				})

				if sel and selEnt then
					local uCard = C.Card(scroll, { LayoutOrder = 3, StrokeColor = p.Gold, ZIndex = 24 })
					C.SectionHeader(uCard, "Manage @" .. sel.username .. " (" .. sel.uid .. ")", nil, 1)

					local sum = Instance.new("TextLabel", uCard)
					sum.Size = UDim2.new(1, 0, 0, 0); sum.AutomaticSize = Enum.AutomaticSize.Y; sum.BackgroundTransparency = 1
					sum.Font = Z100.Theme.Tokens.Fonts.Body; sum.TextSize = 10; sum.TextColor3 = p.TextPrimary
					sum.TextXAlignment = Enum.TextXAlignment.Left; sum.TextWrapped = true; sum.RichText = true; sum.LayoutOrder = 2; sum.ZIndex = 25
					sum.Text = "<b>Rs.799 VIP Bundle:</b> " .. (selEnt.cosmeticsBundle and Util.RichFont("OWNED", p.Success, 10) or Util.RichFont("LOCKED", p.Danger, 10))
						.. "\n<b>Rs.1500 Radio Pass:</b> " .. (selEnt.broadcastMusicPass and Util.RichFont("OWNED", p.Success, 10) or Util.RichFont("LOCKED", p.Danger, 10))
						.. "\n<b>Single Unlocks:</b> " .. Util.CountKeys(selEnt.ownedDecorations) .. " Decors | " .. Util.CountKeys(selEnt.ownedThemes) .. " Themes"

					local pkgRow = Instance.new("Frame", uCard)
					pkgRow.Size = UDim2.new(1, 0, 0, 30); pkgRow.BackgroundTransparency = 1; pkgRow.LayoutOrder = 3; pkgRow.ZIndex = 25

					C.Button(pkgRow, {
						Size = UDim2.new(0.49, 0, 1, 0),
						Variant = selEnt.cosmeticsBundle and "danger" or "gold",
						Text = selEnt.cosmeticsBundle and "Revoke Rs.799" or "Grant Rs.799",
						TextSize = 9, ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								local ok, msg = Backend.AdminSetCosmeticsBundle(sel.uid, not selEnt.cosmeticsBundle)
								Z100.UI.ShowToast(ok and "Updated" or "Error", msg, p.Gold)
								Z100.Router.Navigate("Admin", "Users", true)
							end)
						end,
					})
					C.Button(pkgRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0),
						Variant = selEnt.broadcastMusicPass and "danger" or "success",
						Text = selEnt.broadcastMusicPass and "Revoke Rs.1500" or "Grant Rs.1500",
						TextSize = 9, ZIndex = 26,
						OnClick = function()
							task.spawn(function()
								local ok, msg = Backend.AdminSetBroadcastPass(sel.uid, not selEnt.broadcastMusicPass)
								Z100.UI.ShowToast(ok and "Updated" or "Error", msg, p.Success)
								Z100.Router.Navigate("Admin", "Users", true)
							end)
						end,
					})

					local types = { "decoration", "theme", "badge" }
					local tIdx = 1
					local tBtn
					tBtn = C.Button(uCard, {
						Height = 28, Variant = "ghost", Text = "Item Type: DECORATION (Tap)", TextSize = 9, LayoutOrder = 4, ZIndex = 25,
						OnClick = function() tIdx = (tIdx % #types) + 1; tBtn.Text = "Item Type: " .. types[tIdx]:upper() .. " (Tap)" end,
					})

					local _, itemBox = C.TextInput(uCard, { Placeholder = "Item ID (royal_gold_ring / royal_gold / VIP)...", LayoutOrder = 5, ZIndex = 25 })

					local actRow = Instance.new("Frame", uCard)
					actRow.Size = UDim2.new(1, 0, 0, 28); actRow.BackgroundTransparency = 1; actRow.LayoutOrder = 6; actRow.ZIndex = 25
					C.Button(actRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Variant = "success", Text = "Grant", TextSize = 9, ZIndex = 26,
						OnClick = function()
							local id = itemBox.Text:match("^%s*(.-)%s*$") or ""
							if id == "" then return end
							task.spawn(function()
								local ok, msg = Backend.AdminSetSingleItem(sel.uid, types[tIdx], id, true)
								Z100.UI.ShowToast(ok and "Granted" or "Error", msg, p.Success)
								Z100.Router.Navigate("Admin", "Users", true)
							end)
						end,
					})
					C.Button(actRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "danger", Text = "Revoke", TextSize = 9, ZIndex = 26,
						OnClick = function()
							local id = itemBox.Text:match("^%s*(.-)%s*$") or ""
							if id == "" then return end
							task.spawn(function()
								local ok, msg = Backend.AdminSetSingleItem(sel.uid, types[tIdx], id, false)
								Z100.UI.ShowToast(ok and "Revoked" or "Error", msg, p.Danger)
								Z100.Router.Navigate("Admin", "Users", true)
							end)
						end,
					})

					local modRow = Instance.new("Frame", uCard)
					modRow.Size = UDim2.new(1, 0, 0, 28); modRow.BackgroundTransparency = 1; modRow.LayoutOrder = 7; modRow.ZIndex = 25
					C.Button(modRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Variant = "secondary", Text = "Profile", TextSize = 9, ZIndex = 26,
						OnClick = function() Z100.Router.OpenProfile(sel.uid) end,
					})
					C.Button(modRow, {
						Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "danger", Text = "Blacklist", TextSize = 9, ZIndex = 26,
						OnClick = function()
							if sel.uid == Z100.MyUid then return end
							DB.PutAsync(Nodes.Blacklist .. "/Accs/" .. sel.username:lower(), '"true"')
							Backend.AdminLogAction("blacklist_user", sel.uid, "@" .. sel.username)
							Z100.UI.ShowToast("Blacklisted", "@" .. sel.username .. " restricted.", p.Danger)
						end,
					})
				end

				local dirCard = C.Card(scroll, { LayoutOrder = 4, ZIndex = 24 })
				C.SectionHeader(dirCard, "Recent Users (" .. tostring(#regUsers) .. ")", nil, 1)
				for idx, u in ipairs(regUsers) do
					if idx > 15 then break end
					local b = C.Button(dirCard, {
						Height = 28, Variant = "secondary",
						Text = " @" .. tostring(u.username) .. " | UID: " .. tostring(u.uid),
						TextSize = 9, LayoutOrder = idx + 1, ZIndex = 25,
						OnClick = function()
							Z100.Admin.SelectedUser = { uid = tostring(u.uid), username = tostring(u.username), displayName = tostring(u.displayName or u.username) }
							Z100.Router.Navigate("Admin", "Users", true)
						end,
					})
					b.TextXAlignment = Enum.TextXAlignment.Left
				end

			-- TAB 3: STORE PRICING & COSMETICS AVAILABILITY
			elseif activeTab == "Store" then
				Backend.FetchStoreConfig()
				if adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				local cfg = State.StoreConfig
				local pCard = C.Card(scroll, { LayoutOrder = 2, StrokeColor = Color3.fromRGB(0, 225, 185), ZIndex = 24 })
				C.SectionHeader(pCard, "Paid Store Pricing & Discord", "Syncs live to all users", 1)

				local _, decB = C.TextInput(pCard, { Placeholder = "Decoration Price INR (300)", Text = tostring(cfg.decorationPriceINR), LayoutOrder = 2, ZIndex = 25 })
				local _, thmB = C.TextInput(pCard, { Placeholder = "Theme Price INR (300)", Text = tostring(cfg.themePriceINR), LayoutOrder = 3, ZIndex = 25 })
				local _, bunB = C.TextInput(pCard, { Placeholder = "VIP Bundle Price INR (799)", Text = tostring(cfg.bundlePriceINR), LayoutOrder = 4, ZIndex = 25 })
				local _, musB = C.TextInput(pCard, { Placeholder = "Server Radio Pass INR (1500)", Text = tostring(cfg.broadcastPassPriceINR), LayoutOrder = 5, ZIndex = 25 })
				local _, dUsB = C.TextInput(pCard, { Placeholder = "Owner Discord Username", Text = tostring(cfg.discordContact), LayoutOrder = 6, ZIndex = 25 })
				local _, dUrlB = C.TextInput(pCard, { Placeholder = "Optional Discord Contact URL", Text = tostring(cfg.discordURL or ""), LayoutOrder = 7, ZIndex = 25 })

				C.Button(pCard, {
					Height = 34, Variant = "success", Text = "SAVE STORE CONFIG", TextSize = 10, LayoutOrder = 8, ZIndex = 25,
					OnClick = function()
						cfg.decorationPriceINR = math.max(1, math.floor(tonumber(decB.Text) or 300))
						cfg.themePriceINR = math.max(1, math.floor(tonumber(thmB.Text) or 300))
						cfg.bundlePriceINR = math.max(1, math.floor(tonumber(bunB.Text) or 799))
						cfg.broadcastPassPriceINR = math.max(1, math.floor(tonumber(musB.Text) or 1500))
						if dUsB.Text:match("%S") then cfg.discordContact = dUsB.Text:gsub("^%s+", ""):gsub("%s+$", "") end
						cfg.discordURL = dUrlB.Text:gsub("^%s+", ""):gsub("%s+$", "")
						task.spawn(function()
							local ok, err = Backend.AdminSaveStoreConfig()
							Z100.UI.ShowToast(ok and "Config Saved" or "Error", ok and "Store pricing & Discord updated!" or tostring(err), p.Success)
						end)
					end,
				})

				local tCard = C.Card(scroll, { LayoutOrder = 3, ZIndex = 24 })
				C.SectionHeader(tCard, "Toggle Cosmetics Availability", "Tap to enable/disable in Store", 1)
				local ord = 2
				for _, d in ipairs(Z100.Catalog.Decorations) do
					local en = Backend.IsDecorationEnabled(d.id)
					C.Button(tCard, {
						Height = 26, Variant = en and "secondary" or "danger",
						Text = "Decor: " .. d.name .. " - " .. (en and "ON" or "OFF"),
						TextSize = 9, LayoutOrder = ord, ZIndex = 25,
						OnClick = function()
							cfg.disabledDecorations[d.id] = en and true or nil
							task.spawn(function() Backend.AdminSaveStoreConfig(); Z100.Router.Navigate("Admin", "Store", true) end)
						end,
					})
					ord = ord + 1
				end
				for _, t in ipairs(Z100.Catalog.ProfileThemes) do
					local en = Backend.IsThemeEnabled(t.id)
					C.Button(tCard, {
						Height = 26, Variant = en and "secondary" or "danger",
						Text = "Theme: " .. t.name .. " - " .. (en and "ON" or "OFF"),
						TextSize = 9, LayoutOrder = ord, ZIndex = 25,
						OnClick = function()
							cfg.disabledThemes[t.id] = en and true or nil
							task.spawn(function() Backend.AdminSaveStoreConfig(); Z100.Router.Navigate("Admin", "Store", true) end)
						end,
					})
					ord = ord + 1
				end

			-- TAB 4: MODERATION, SAME-SERVER BROADCAST MUSIC, TEXT BROADCAST & REPORTS
			elseif activeTab == "Moderation" then
				local sReports = Backend.AdminFetchReportedStories()
				local uReports = Backend.AdminFetchUserReports()
				local logs = Backend.AdminFetchLogs()

				if adminRenderSeq ~= mySeq or not scroll or not scroll.Parent then return end
				if skel and skel.Parent then skel:Destroy() end

				local bcmCard = C.Card(scroll, { LayoutOrder = 2, StrokeColor = Color3.fromRGB(0, 232, 192), ZIndex = 24 })
				C.SectionHeader(bcmCard, "Same-Server Broadcast Music", "Everyone in THIS server locks onto exact line!", 1)

				local _, bcmQueryBox = C.TextInput(bcmCard, {
					Placeholder = "Song name, YouTube URL, or 11-char videoId...",
					LayoutOrder = 2,
					ZIndex = 25,
				})
				local _, bcmVolBox = C.TextInput(bcmCard, {
					Placeholder = "Broadcast Volume 10-100 (default 70)",
					Text = "70",
					LayoutOrder = 3,
					ZIndex = 25,
				})

				local bcmRow = Instance.new("Frame", bcmCard)
				bcmRow.Size = UDim2.new(1, 0, 0, 30); bcmRow.BackgroundTransparency = 1; bcmRow.LayoutOrder = 4; bcmRow.ZIndex = 25

				C.Button(bcmRow, {
					Size = UDim2.new(0.56, -2, 1, 0),
					BackgroundColor3 = Color3.fromRGB(0, 212, 168),
					TextColor3 = Color3.fromRGB(8, 18, 18),
					Text = "SYNC & BROADCAST",
					TextSize = 9,
					ZIndex = 26,
					OnClick = function()
						local q = bcmQueryBox.Text:match("^%s*(.-)%s*$") or ""
						if q == "" then
							Z100.UI.ShowToast("Missing Song", "Enter a song name or YouTube URL first.", p.Warning)
							return
						end
						local vol = math.clamp(tonumber(bcmVolBox.Text) or 70, 10, 100)
						task.spawn(function()
							Z100.UI.ShowToast("Syncing Server...", "Pre-caching & locking beat for all users in this server...", Color3.fromRGB(0, 235, 195))
							local ok, msg = Z100.BroadcastMusic.AdminStart(q, vol)
							Z100.UI.ShowToast(ok and "Server Radio LIVE" or "Error", msg, ok and p.Success or p.Danger)
						end)
					end,
				})

				C.Button(bcmRow, {
					Size = UDim2.new(0.44, -2, 1, 0),
					Position = UDim2.new(0.56, 4, 0, 0),
					Variant = "danger",
					Text = "STOP ALL",
					TextSize = 9,
					ZIndex = 26,
					OnClick = function()
						task.spawn(function()
							local ok, msg = Z100.BroadcastMusic.AdminStop()
							Z100.UI.ShowToast(ok and "Stopped" or "Error", msg, p.Danger)
						end)
					end,
				})

				local sysCard = C.Card(scroll, { LayoutOrder = 3, StrokeColor = p.Danger, ZIndex = 24 })
				C.SectionHeader(sysCard, "Text Broadcast, Chat Lock & Unban", nil, 1)

				local _, bcBox = C.TextInput(sysCard, { Placeholder = "Global announcement banner message...", LayoutOrder = 2, ZIndex = 25 })
				C.Button(sysCard, {
					Variant = "danger", Text = "SEND TEXT BROADCAST", TextSize = 10, LayoutOrder = 3, ZIndex = 25,
					OnClick = function()
						local txt = bcBox.Text:match("^%s*(.-)%s*$") or ""
						if txt == "" then return end
						bcBox.Text = ""
						DB.PutAsync(Nodes.Broadcasts .. "/msg", '"' .. txt:gsub('"', "'") .. '"')
						DB.PutAsync(Nodes.Broadcasts .. "/time", Util.Now())
						Backend.AdminLogAction("broadcast", "", txt)
						Z100.UI.ShowGlobalBanner(txt)
					end,
				})

				local lkRow = Instance.new("Frame", sysCard)
				lkRow.Size = UDim2.new(1, 0, 0, 28); lkRow.BackgroundTransparency = 1; lkRow.LayoutOrder = 4; lkRow.ZIndex = 25
				C.Button(lkRow, {
					Size = UDim2.new(0.49, 0, 1, 0), Variant = "danger", Text = "Lock Chat", TextSize = 9, ZIndex = 26,
					OnClick = function()
						DB.PutAsync(Nodes.Locks .. "/" .. State.JobId, true)
						Z100.Chat.SetLockState(true)
						Z100.UI.ShowToast("Locked", "Server chat locked.", p.Danger)
					end,
				})
				C.Button(lkRow, {
					Size = UDim2.new(0.49, 0, 1, 0), Position = UDim2.new(0.51, 0, 0, 0), Variant = "success", Text = "Unlock Chat", TextSize = 9, ZIndex = 26,
					OnClick = function()
						DB.DeleteAsync(Nodes.Locks .. "/" .. State.JobId)
						Z100.Chat.SetLockState(false)
						Z100.UI.ShowToast("Unlocked", "Server chat unlocked.", p.Success)
					end,
				})

				local _, unbanBox = C.TextInput(sysCard, { Placeholder = "Unban Roblox Username...", LayoutOrder = 5, ZIndex = 25 })
				C.Button(sysCard, {
					Variant = "primary", Text = "UNBAN ACCOUNT", TextSize = 10, LayoutOrder = 6, ZIndex = 25,
					OnClick = function()
						local u = unbanBox.Text:match("^%s*(.-)%s*$") or ""
						if u == "" then return end
						unbanBox.Text = ""
						task.spawn(function()
							local low = u:lower()
							local hw = DB.Get(Nodes.Blacklist .. "/Accs/" .. low)
							DB.Delete(Nodes.Blacklist .. "/Accs/" .. low)
							if type(hw) == "string" and hw ~= "" and hw ~= "true" then DB.Delete(Nodes.Blacklist .. "/HWs/" .. hw) end
							Backend.AdminLogAction("unban_user", "", "@" .. u)
							Z100.UI.ShowToast("Unbanned", "@" .. u .. " removed from blacklist.", p.Success)
						end)
					end,
				})

				local repCard = C.Card(scroll, { LayoutOrder = 4, StrokeColor = p.Warning, ZIndex = 24 })
				C.SectionHeader(repCard, "Reported Stories (" .. tostring(#sReports) .. ")", nil, 1)
				if #sReports == 0 then
					local em = Instance.new("TextLabel", repCard); em.Size = UDim2.new(1, 0, 0, 20); em.BackgroundTransparency = 1
					em.Font = Z100.Theme.Tokens.Fonts.Body; em.TextSize = 10; em.TextColor3 = p.TextMuted; em.TextXAlignment = Enum.TextXAlignment.Left
					em.Text = "No reported stories."; em.LayoutOrder = 2; em.ZIndex = 25
				else
					for idx, rep in ipairs(sReports) do
						local row = Instance.new("Frame", repCard)
						row.Size = UDim2.new(1, 0, 0, 68); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx + 1; row.ZIndex = 25
						C.Corner(row, Z100.Theme.Tokens.Radius.SM)
						local t = Instance.new("TextLabel", row); t.Size = UDim2.new(1, -12, 0, 34); t.Position = UDim2.new(0, 6, 0, 3)
						t.BackgroundTransparency = 1; t.Font = Z100.Theme.Tokens.Fonts.Body; t.TextSize = 9; t.TextColor3 = p.TextPrimary
						t.TextXAlignment = Enum.TextXAlignment.Left; t.TextWrapped = true; t.RichText = true; t.ZIndex = 26
						t.Text = "<b>@" .. Util.EscapeRichText(tostring(rep.ownerName)) .. "</b> | By @" .. Util.EscapeRichText(tostring(rep.reporterName)) .. "\n"
							.. Util.RichFont(tostring(rep.reason), p.Warning, 9)

						C.Button(row, {
							Size = UDim2.new(0.52, -6, 0, 22), Position = UDim2.new(0, 6, 1, -26), Variant = "danger", Text = "Delete Story", TextSize = 9, ZIndex = 26,
							OnClick = function()
								task.spawn(function()
									Backend.AdminResolveStoryReport(rep, true)
									Z100.Router.Navigate("Admin", "Moderation", true)
								end)
							end,
						})
						C.Button(row, {
							Size = UDim2.new(0.46, -6, 0, 22), Position = UDim2.new(0.54, 0, 1, -26), Variant = "secondary", Text = "Dismiss", TextSize = 9, ZIndex = 26,
							OnClick = function()
								task.spawn(function()
									Backend.AdminResolveStoryReport(rep, false)
									Z100.Router.Navigate("Admin", "Moderation", true)
								end)
							end,
						})
					end
				end

				if #uReports > 0 then
					local urCard = C.Card(scroll, { LayoutOrder = 5, ZIndex = 24 })
					C.SectionHeader(urCard, "User Reports (" .. tostring(#uReports) .. ")", nil, 1)
					for idx, ur in ipairs(uReports) do
						if idx > 8 then break end
						local row = Instance.new("Frame", urCard)
						row.Size = UDim2.new(1, 0, 0, 38); row.BackgroundColor3 = p.SurfaceElev; row.ClipsDescendants = true; row.LayoutOrder = idx + 1; row.ZIndex = 25
						C.Corner(row, Z100.Theme.Tokens.Radius.SM)
						local t = Instance.new("TextLabel", row); t.Size = UDim2.new(1, -74, 1, -4); t.Position = UDim2.new(0, 6, 0, 2)
						t.BackgroundTransparency = 1; t.Font = Z100.Theme.Tokens.Fonts.Body; t.TextSize = 9; t.TextColor3 = p.TextPrimary
						t.TextXAlignment = Enum.TextXAlignment.Left; t.TextWrapped = true; t.ZIndex = 26
						t.Text = "UID " .. tostring(ur.targetUid) .. " | " .. tostring(ur.reason)
						C.Button(row, {
							Size = UDim2.new(0, 60, 0, 24), Position = UDim2.new(1, -66, 0.5, -12), Variant = "secondary", Text = "Dismiss", TextSize = 9, ZIndex = 26,
							OnClick = function()
								task.spawn(function() Backend.AdminDismissUserReport(ur.id); Z100.Router.Navigate("Admin", "Moderation", true) end)
							end,
						})
					end
				end

				if #logs > 0 then
					local logCard = C.Card(scroll, { LayoutOrder = 6, ZIndex = 24 })
					C.SectionHeader(logCard, "Recent Admin Audit Logs", nil, 1)
					for idx = 1, math.min(6, #logs) do
						local lg = logs[idx]
						local lt = Instance.new("TextLabel", logCard)
						lt.Size = UDim2.new(1, 0, 0, 18); lt.BackgroundTransparency = 1; lt.Font = Z100.Theme.Tokens.Fonts.Body
						lt.TextSize = 9; lt.TextColor3 = p.TextSecondary; lt.TextXAlignment = Enum.TextXAlignment.Left; lt.ClipsDescendants = true
						lt.Text = string.format("- [%s] @%s: %s", Util.TimeAgo(lg.timestamp), tostring(lg.adminName), tostring(lg.action))
						lt.LayoutOrder = idx + 1; lt.ZIndex = 25
					end
				end
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION C : UNIFIED SCREEN ROUTER (Z100.Router)]
	-- ===================================================================== --
	function Z100.Router.Navigate(screenId, param, skipHistory)
		local host = Z100.UI.ContentHost
		if not host or not host.Parent then return end

		local prev = State.ActiveScreen
		if prev == "MusicStudio" and screenId ~= "MusicStudio" then
			Z100.Music.StopAudio("ZaynV100_MusicAudio")
		end
		if prev == "StoryEditor" and screenId ~= "StoryEditor" then
			Z100.Music.StopAudio("ZaynV100_StoryAudio")
		end
		if prev == "Messages" and screenId ~= "Messages" then
			Z100.Chat.ClearMyTyping()
			State.InboxRefreshFn = nil
		end

		if not skipHistory and prev and prev ~= screenId then
			table.insert(State.ScreenHistory, { Screen = prev })
			while #State.ScreenHistory > 12 do table.remove(State.ScreenHistory, 1) end
		end

		State.ActiveScreen = screenId
		Util.RunScreenCleanup()
		Z100.Chat.CancelActionBar()

		for _, ch in ipairs(host:GetChildren()) do
			ch:Destroy()
		end

		if Z100.UI.BackBtn then
			local showBack = (#State.ScreenHistory > 0 and screenId ~= "Home")
			Z100.UI.BackBtn.Visible = showBack
			if Z100.UI.HeaderTitle then
				Z100.UI.HeaderTitle.Position = showBack and UDim2.new(0, 36, 0, 4) or UDim2.new(0, 12, 0, 4)
			end
			if Z100.UI.HeaderSub then
				Z100.UI.HeaderSub.Position = showBack and UDim2.new(0, 36, 0, 22) or UDim2.new(0, 12, 0, 22)
			end
		end

		if screenId == "Home" then
			if Z100.UI.HeaderTitle then Z100.UI.HeaderTitle.Text = "ZAYN SOCIAL V100.6" end
			if Z100.UI.HeaderSub then Z100.UI.HeaderSub.Text = "TITANGUARD OMNI-SYNC" end
			Z100.Screens.RenderHome(host)
		elseif screenId == "Messages" then
			Z100.Screens.RenderMessages(host)
		elseif screenId == "Notifications" then
			Z100.Screens.RenderNotifications(host)
		elseif screenId == "Stories" then
			Z100.Screens.RenderStories(host)
		elseif screenId == "StoryEditor" then
			Z100.Screens.RenderStoryEditor(host)
		elseif screenId == "Profile" then
			Z100.Screens.RenderProfile(host, param or State.ViewingProfileUid)
		elseif screenId == "ProfileEditor" then
			Z100.Screens.RenderProfileEditor(host)
		elseif screenId == "MusicStudio" then
			Z100.Screens.RenderMusicStudio(host)
		elseif screenId == "BroadcastMusic" then
			Z100.Screens.RenderBroadcastMusic(host)
		elseif screenId == "PremiumStore" then
			Z100.Screens.RenderStore(host, param or State.StoreTab)
		elseif screenId == "Settings" then
			Z100.Screens.RenderSettings(host)
		elseif screenId == "Admin" then
			Z100.Screens.RenderAdmin(host, param or State.AdminTab)
		end

		Z100.UI.UpdateNavActive(screenId)
	end

	function Z100.Router.GoBack()
		local last = table.remove(State.ScreenHistory)
		if last and last.Screen then
			Z100.Router.Navigate(last.Screen, nil, true)
		else
			Z100.Router.Navigate("Home", nil, true)
		end
	end

	function Z100.Router.OpenProfile(uid)
		local uidStr = Util.NormalizeUid(uid) or Z100.MyUid
		State.ViewingProfileUid = uidStr
		Z100.Router.Navigate("Profile", uidStr)
	end

	function Z100.Router.OpenStore(tabName)
		State.StoreTab = tabName or "Decorations"
		Z100.Router.Navigate("PremiumStore", State.StoreTab)
	end

	function Z100.Router.RefreshCurrent()
		Z100.Router.Navigate(State.ActiveScreen, nil, true)
	end

	-- ===================================================================== --
	-- [SECTION D : ALL-DEVICE REALTIME SYNC (CHAT, SECURE WELCOME & RADIO)]
	-- ===================================================================== --
	local lastBroadcastTs = Util.Now()

	local function syncServerChat(silentInitial)
		local raw = DB.Get(Nodes.ServerChat .. "/" .. State.JobId)
		if type(raw) ~= "table" then return end

		if type(raw._typ) == "table" then
			State.TypingUsers.Server = raw._typ
		else
			State.TypingUsers.Server = {}
		end

		local srvKey = Crypto.ServerSalt .. State.JobId
		local nowTs = Util.Now()
		local parsed = {}

		for msgId, item in pairs(raw) do
			if msgId ~= "_typ" and type(item) == "table" and item.m and item.s then
				local msgTs = tonumber(item.t) or nowTs
				if nowTs - msgTs > Z100.Config.Limits.ServerChatTTL then
					DB.DeleteAsync(Nodes.ServerChat .. "/" .. State.JobId .. "/" .. msgId)
				else
					local isSysMsg = (item.sys == true) or (tostring(item.s) == "[System]")
					local validMsg = true
					if isSysMsg then
						-- Strict Anti-Spoof Check: Only valid signed [System] welcome keys are accepted!
						local sUid = tostring(item.sysUid or item.u or "")
						local expectedKey = Crypto.SignSystemWelcome(State.JobId, sUid, msgTs)
						if tostring(item.sysKey or "") ~= expectedKey then
							validMsg = false
						end
					end

					if validMsg then
						local plain = Crypto.Decrypt(srvKey, item.m, item.sign)
						if plain then
							local uid = isSysMsg and 0 or (tonumber(item.u) or 1)
							local senderStr = isSysMsg and "[System]" or tostring(item.s)
							if not isSysMsg then
								Util.RegisterAccount(senderStr, senderStr, uid)
							end
							table.insert(parsed, {
								ID = tostring(msgId),
								Sender = senderStr,
								UserID = uid,
								Msg = plain,
								Time = msgTs,
								Edited = (plain:sub(1, 5) == "[EDT]"),
								Reactions = type(item._rct) == "table" and item._rct or {},
								IsSys = isSysMsg,
							})
						end
					end
				end
			end
		end

		table.sort(parsed, function(a, b) return a.Time < b.Time end)
		State.Cache.Server = parsed

		local viewingServer = (State.ActiveScreen == "Messages" and State.ChatSubMode == "Server")
		for _, msg in ipairs(parsed) do
			local alreadyRendered = viewingServer and (State.ActiveBubbles[msg.ID] ~= nil) and State.ActiveBubbles[msg.ID].Parent ~= nil
			if not State.SeenMsgIds[msg.ID] then
				State.SeenMsgIds[msg.ID] = true
				if viewingServer and not alreadyRendered then
					Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions)
				elseif not silentInitial and State.Prefs.NotifyMessages and msg.UserID ~= Z100.Player.UserId then
					local isMention = (not msg.IsSys) and Z100.Chat.MentionsMe(msg.Msg)
					local toastTitle = msg.IsSys and "[System]"
						or (isMention and ("@MENTION: " .. Util.GetAccount(msg.Sender).DisplayName) or ("Chat: " .. Util.GetAccount(msg.Sender).DisplayName))
					local toastCol = (msg.IsSys or isMention) and Z100.Theme.Get().Gold or Z100.Theme.Get().Accent
					Z100.UI.ShowToast(toastTitle, msg.Msg, toastCol, msg.IsSys and nil or msg.UserID, function()
						State.ChatSubMode = "Server"
						Z100.Router.Navigate("Messages")
					end)
				end
			elseif viewingServer then
				if not alreadyRendered then
					Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions)
				else
					Z100.Chat.UpdateBubbleReactions(msg.ID, msg.Reactions)
				end
			end
		end

		if viewingServer then
			Z100.Chat.UpdateTypingIndicator()
		end
	end

	local function syncDMs(silentInitial)
		local raw = DB.Get(Nodes.DMs .. "/" .. Z100.MyNameLower)
		local inboxChanged = false

		if type(raw) == "table" then
			local nowTs = Util.Now()
			for rawPartnerKey, convo in pairs(raw) do
				if type(convo) == "table" then
					local partnerLow = tostring(rawPartnerKey):lower()

					if type(convo._typ) == "table" then
						State.TypingUsers.DM[partnerLow] = convo._typ
					else
						State.TypingUsers.DM[partnerLow] = nil
					end

					local dmKey = Crypto.GetDMKey(Z100.MyNameLower, partnerLow)
					local list = {}

					for msgId, item in pairs(convo) do
						if msgId ~= "_typ" and type(item) == "table" and item.m and item.s then
							local msgTs = tonumber(item.t) or nowTs
							if nowTs - msgTs <= Z100.Config.Limits.DMTTL then
								local plain = Crypto.Decrypt(dmKey, item.m, item.sign)
								if plain then
									local uid = tonumber(item.u) or 1
									local senderStr = tostring(item.s)
									Util.RegisterAccount(senderStr, senderStr, uid)
									table.insert(list, {
										ID = tostring(msgId),
										Sender = senderStr,
										UserID = uid,
										Msg = plain,
										Time = msgTs,
										Edited = (plain:sub(1, 5) == "[EDT]"),
										Reactions = type(item._rct) == "table" and item._rct or {},
									})
								end
							end
						end
					end

					table.sort(list, function(a, b) return a.Time < b.Time end)
					local prevCount = State.Cache.DMs[partnerLow] and #State.Cache.DMs[partnerLow] or 0
					if #list ~= prevCount then
						inboxChanged = true
					end
					State.Cache.DMs[partnerLow] = list

					local viewingThisDM = (State.ActiveScreen == "Messages" and State.ChatSubMode == "DM" and State.ActiveDM == partnerLow)
					local gotNewFromPartner = false
					for _, msg in ipairs(list) do
						local alreadyRendered = viewingThisDM and (State.ActiveBubbles[msg.ID] ~= nil) and State.ActiveBubbles[msg.ID].Parent ~= nil
						if not State.SeenMsgIds[msg.ID] then
							State.SeenMsgIds[msg.ID] = true
							inboxChanged = true
							if viewingThisDM and not alreadyRendered then
								Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions)
								Z100.Chat.SetLastRead(partnerLow, nowTs)
								if msg.UserID ~= Z100.Player.UserId then
									gotNewFromPartner = true
								end
							elseif not silentInitial and State.Prefs.NotifyMessages and msg.UserID ~= Z100.Player.UserId then
								Z100.UI.ShowToast("DM: " .. Util.GetAccount(msg.Sender).DisplayName, msg.Msg, Color3.fromRGB(0, 220, 175), msg.UserID, function()
									State.ChatSubMode = "DM"
									State.ActiveDM = partnerLow
									Z100.Router.Navigate("Messages")
								end)
							end
						elseif viewingThisDM then
							if not alreadyRendered then
								Z100.Chat.RenderBubble(msg.Sender, msg.UserID, msg.Msg, msg.Time, msg.ID, msg.Edited, msg.Reactions)
							else
								Z100.Chat.UpdateBubbleReactions(msg.ID, msg.Reactions)
							end
						end
					end

					if gotNewFromPartner then
						DB.PutAsync(Nodes.ReadReceipts .. "/" .. partnerLow .. "/" .. Z100.MyNameLower, nowTs)
					end
				end
			end
		end

		if inboxChanged and State.ActiveScreen == "Messages" and State.ChatSubMode == "DM_Inbox" and type(State.InboxRefreshFn) == "function" then
			pcall(State.InboxRefreshFn)
		end

		if State.ActiveScreen == "Messages" and State.ChatSubMode == "DM" and State.ActiveDM then
			local partnerLow = State.ActiveDM
			local pSeen = DB.Get(Nodes.ReadReceipts .. "/" .. Z100.MyNameLower .. "/" .. partnerLow)
			if tonumber(pSeen) then
				Z100.Chat.UpdateDMSeenStatus(partnerLow, tonumber(pSeen))
			end
			Z100.Chat.UpdateTypingIndicator()
		end

		Z100.UI.UpdateBadges()
	end

	local function syncSystemControls()
		-- 1. Chat Lock State
		local locked = DB.Get(Nodes.Locks .. "/" .. State.JobId)
		local isLocked = (locked == true or locked == "true")
		if isLocked ~= State.IsLocked then
			Z100.Chat.SetLockState(isLocked)
		end

		-- 2. Global Text Broadcast
		local bc = DB.Get(Nodes.Broadcasts)
		if type(bc) == "table" and bc.msg and tonumber(bc.time) and tonumber(bc.time) > lastBroadcastTs then
			lastBroadcastTs = tonumber(bc.time)
			Z100.UI.ShowGlobalBanner(bc.msg)
		end

		-- 3. Same-Server-Only Zero-Drift Broadcast Music (JobId Scoped!)
		local bcm = DB.Get(Z100.BroadcastMusic.GetServerNode())
		if type(bcm) == "table" then
			if bcm.active == true then
				if not State.BroadcastMusicMutedLocally or tostring(bcm.id) ~= State.LastBroadcastMusicId then
					Z100.BroadcastMusic.PlayIncoming(bcm)
				end
			else
				if State.ActiveBroadcastMusic ~= nil then
					Z100.BroadcastMusic.StopLocal()
				end
			end
		end
	end

	local function startBackgroundLoops()
		-- Fast Loop (~1.8s): Server Chat, Smart Typing, Same-Server Radio & Active DM Seen
		task.spawn(function()
			syncServerChat(true)
			pcall(syncSystemControls)
			-- Broadcast our secure signed [System] Welcome message once per server!
			pcall(Z100.Chat.SendSecureWelcome)

			while not ENV.ZaynV100_Unloading and Z100.UI.ScreenGui and Z100.UI.ScreenGui.Parent do
				task.wait(1.8)
				if ENV.ZaynV100_Unloading then break end
				pcall(syncServerChat, false)
				pcall(syncSystemControls)
				if State.ActiveScreen == "Messages" and State.ChatSubMode == "DM" and State.ActiveDM then
					pcall(function()
						local partnerLow = State.ActiveDM
						local pSeen = DB.Get(Nodes.ReadReceipts .. "/" .. Z100.MyNameLower .. "/" .. partnerLow)
						if tonumber(pSeen) then
							Z100.Chat.UpdateDMSeenStatus(partnerLow, tonumber(pSeen))
						end
					end)
				end
			end
		end)

		-- Medium Loop (~2.5s): Direct Messages, DM Typing & Live Inbox Auto-Refresh
		task.spawn(function()
			syncDMs(true)
			while not ENV.ZaynV100_Unloading and Z100.UI.ScreenGui and Z100.UI.ScreenGui.Parent do
				task.wait(2.5)
				if ENV.ZaynV100_Unloading then break end
				pcall(syncDMs, false)
			end
		end)

		-- Slow Loop (~20s): Presence, Notifications, Requests, Entitlements & Security
		task.spawn(function()
			Backend.HeartbeatPresence()
			Backend.FetchMyNotifs(true)
			Backend.FetchMyRequests()
			Z100.UI.UpdateBadges()

			while not ENV.ZaynV100_Unloading and Z100.UI.ScreenGui and Z100.UI.ScreenGui.Parent do
				task.wait(20)
				if ENV.ZaynV100_Unloading then break end
				pcall(Backend.HeartbeatPresence)
				pcall(Backend.FetchMyNotifs, false)
				pcall(Backend.FetchMyRequests)
				pcall(Backend.FetchEntitlements, Z100.MyUid, true)
				pcall(Backend.FetchStoreConfig)
				pcall(Z100.UI.UpdateBadges)
				pcall(Z100.Security.CheckBlacklist)
			end
		end)
	end

	-- ===================================================================== --
	-- [SECTION E : INSTANT FINAL BOOT SEQUENCE + AUTO RP NAME]
	-- ===================================================================== --
	Z100.UI.BuildMasterShell()

	-- Auto-set RP Name to 🌻 ᴢᴀʏɴ ᴄʜᴀᴛ 🌻 immediately on execute!
	Util.ApplyAutoRPName(Z100.Config.AutoRPName)

	for _, plr in ipairs(Players:GetPlayers()) do
		Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
	end
	Util.TrackConn(Players.PlayerAdded:Connect(function(plr)
		Util.RegisterAccount(plr.Name, plr.DisplayName, plr.UserId)
	end))

	-- Render Home IMMEDIATELY at 0ms (No waiting for Firebase!)
	Z100.Router.Navigate("Home", nil, true)

	-- Hydrate profile, entitlements, blocks & stories silently in background
	task.spawn(function()
		pcall(Backend.FetchStoreConfig)
		pcall(Backend.FetchEntitlements, Z100.MyUid, true)
		pcall(Backend.FetchProfile, Z100.MyUid, true)
		pcall(Backend.FetchMyBlocks)
		pcall(Backend.FetchGraph, Z100.MyUid, true)
		pcall(Backend.FetchUserStories, Z100.MyUid, true)
		pcall(Z100.UI.ApplyDesignTheme)
	end)

	startBackgroundLoops()

	print("[ZAYN SOCIAL V100.6] TITANGUARD OMNI-SYNC FULLY BOOTED ON " .. tostring(Z100.Exec.Name) .. "!")
end
