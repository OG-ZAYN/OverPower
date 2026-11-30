-- ZAYN V102.0 EXACT CONNECTION DIAGNOSTIC TEST
local HttpService = game:GetService("HttpService")
local Players = game:GetService("Players")
local LP = Players.LocalPlayer

local URL = "https://maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app"
local reqFn = request or http_request or (syn and syn.request) or (http and http.request) or (fluxus and fluxus.request)
local execName = (identifyexecutor and select(2, pcall(identifyexecutor))) or (getexecutorname and select(2, pcall(getexecutorname))) or "Unknown"

local logs = {}
local function log(msg)
	table.insert(logs, tostring(msg))
	print("[ZAYN TEST] " .. tostring(msg))
end

log("Executor: " .. tostring(execName))
log("User: @" .. LP.Name .. " | UID: " .. tostring(LP.UserId))
log("HTTP Func: " .. (reqFn and "FOUND" or "MISSING!"))

if reqFn then
	-- TEST 1: GET Presence (Same as your current script - WITH Content-Type)
	local ok1, r1 = pcall(reqFn, {
		Url = URL .. "/ZAYN_V100_PRESENCE.json",
		Method = "GET",
		Headers = { ["Content-Type"] = "application/json" }
	})
	log("1) GET (with Content-Type): ok=" .. tostring(ok1) .. " | Code=" .. tostring(ok1 and r1 and r1.StatusCode) .. " | Body=" .. tostring(ok1 and r1 and tostring(r1.Body):sub(1, 70)))

	-- TEST 2: GET Presence (WITHOUT Content-Type)
	local ok2, r2 = pcall(reqFn, {
		Url = URL .. "/ZAYN_V100_PRESENCE.json",
		Method = "GET"
	})
	log("2) GET (no header): ok=" .. tostring(ok2) .. " | Code=" .. tostring(ok2 and r2 and r2.StatusCode) .. " | Body=" .. tostring(ok2 and r2 and tostring(r2.Body):sub(1, 70)))

	-- TEST 3: PUT Presence (Exact payload your script sends)
	local payload = HttpService:JSONEncode({
		uid = tostring(LP.UserId),
		username = LP.Name,
		displayName = LP.DisplayName,
		online = true,
		lastSeen = os.time(),
		jobId = tostring(game.JobId ~= "" and game.JobId or ("PLACE_" .. game.PlaceId)):gsub("[^%w_]", ""),
		rawJobId = tostring(game.JobId or ""),
		placeId = game.PlaceId,
		gameName = "TestGame"
	})

	local ok3, r3 = pcall(reqFn, {
		Url = URL .. "/ZAYN_V100_PRESENCE/" .. tostring(LP.UserId) .. ".json",
		Method = "PUT",
		Headers = { ["Content-Type"] = "application/json" },
		Body = payload
	})
	log("3) PUT Presence: ok=" .. tostring(ok3) .. " | Code=" .. tostring(ok3 and r3 and r3.StatusCode) .. " | Body=" .. tostring(ok3 and r3 and tostring(r3.Body):sub(1, 80)))

	-- TEST 4: POST + Override fallback (if PUT fails on their executor)
	local ok4, r4 = pcall(reqFn, {
		Url = URL .. "/ZAYN_V100_PRESENCE/" .. tostring(LP.UserId) .. ".json",
		Method = "POST",
		Headers = { ["Content-Type"] = "application/json", ["X-HTTP-Method-Override"] = "PUT" },
		Body = payload
	})
	log("4) POST Override: ok=" .. tostring(ok4) .. " | Code=" .. tostring(ok4 and r4 and r4.StatusCode) .. " | Body=" .. tostring(ok4 and r4 and tostring(r4.Body):sub(1, 80)))
end

-- Show result directly on screen so user can screenshot easily
local sg = Instance.new("ScreenGui")
sg.Name = "ZaynDiagTest"
sg.ResetOnSpawn = false
pcall(function() sg.Parent = (gethui and gethui()) or game:GetService("CoreGui") end)
if not sg.Parent then sg.Parent = LP:WaitForChild("PlayerGui") end

local f = Instance.new("Frame", sg)
f.Size = UDim2.new(0, 380, 0, 260)
f.Position = UDim2.new(0.5, -190, 0.5, -130)
f.BackgroundColor3 = Color3.fromRGB(14, 14, 22)
Instance.new("UICorner", f).CornerRadius = UDim.new(0, 10)

local t = Instance.new("TextLabel", f)
t.Size = UDim2.new(1, -16, 1, -40)
t.Position = UDim2.new(0, 8, 0, 8)
t.BackgroundTransparency = 1
t.Font = Enum.Font.Code
t.TextSize = 11
t.TextColor3 = Color3.fromRGB(235, 245, 255)
t.TextXAlignment = Enum.TextXAlignment.Left
t.TextYAlignment = Enum.TextYAlignment.Top
t.TextWrapped = true
t.Text = table.concat(logs, "\n\n")

local b = Instance.new("TextButton", f)
b.Size = UDim2.new(0, 90, 0, 26)
b.Position = UDim2.new(0.5, -45, 1, -32)
b.BackgroundColor3 = Color3.fromRGB(220, 50, 70)
b.TextColor3 = Color3.fromRGB(255, 255, 255)
b.Font = Enum.Font.GothamBold
b.TextSize = 11
b.Text = "CLOSE"
Instance.new("UICorner", b).CornerRadius = UDim.new(0, 6)
b.MouseButton1Click:Connect(function() sg:Destroy() end)
