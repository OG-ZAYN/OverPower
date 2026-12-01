-- ========================================================================= --
--  ZAYN V103.0 — CLOUDFLARE PROXY CONNECTION TEST (WITH COPY REPORT UI)
-- ========================================================================= --
local Players = game:GetService("Players")
local HttpService = game:GetService("HttpService")
local LocalPlayer = Players.LocalPlayer

local PROXY_BASE = "https://zayn-proxy.clipifyindia0.workers.dev"
local SECRET_KEY = "ZAYN_V103_LOCK_9988"
local uid = tostring(LocalPlayer.UserId)
local testUrl = PROXY_BASE .. "/ZAYN_V100_PRESENCE/" .. uid .. ".json"

local execName = "Unknown"
pcall(function()
	if type(identifyexecutor) == "function" then
		local n, v = identifyexecutor()
		execName = tostring(n or "Unknown") .. (v and (" " .. tostring(v)) or "")
	elseif type(getexecutorname) == "function" then
		execName = tostring(getexecutorname())
	end
end)

local req = request
	or http_request
	or (type(syn) == "table" and syn.request)
	or (type(http) == "table" and http.request)
	or (type(fluxus) == "table" and fluxus.request)
	or (type(getgenv) == "function" and getgenv().request)

local function callReq(method, headers, body)
	if type(req) ~= "function" then return 0, "NO_REQ_FN" end
	local ok, r = pcall(req, { Url = testUrl, Method = method, Headers = headers, Body = body })
	if not ok then return 0, "LUA_ERR: " .. tostring(r):sub(1, 60) end
	if type(r) ~= "table" then return 0, "NON_TABLE" end
	local code = tonumber(r.StatusCode or r.Status or r.status_code or 0) or 0
	local b = tostring(r.Body or r.body or ""):gsub("[\r\n]+", " "):sub(1, 80)
	return code, b
end

local hdrs = {
	["Content-Type"] = "application/json",
	["Accept"] = "application/json",
	["X-Zayn-Key"] = SECRET_KEY,
}

local payload = HttpService:JSONEncode({
	uid = uid,
	username = LocalPlayer.Name,
	displayName = LocalPlayer.DisplayName,
	online = true,
	lastSeen = math.floor(workspace:GetServerTimeNow()),
	jobId = tostring(game.JobId ~= "" and game.JobId or "TEST_JOB"),
})

-- 1. Security Check (Bina key ke 404 aana chahiye)
local lockCode, lockBody = callReq("GET", { ["Accept"] = "application/json" }, nil)
-- 2. Authenticated GET
local getCode, getBody = callReq("GET", hdrs, nil)
-- 3. Authenticated PUT
local putCode, putBody = callReq("PUT", hdrs, payload)

local isFixed = (getCode == 200 and putCode == 200)
local statusText = isFixed and "✅ FIXED! PROXY 100% WORKING" or "❌ FAILED! CHECK REPORT BELOW"

local report = table.concat({
	"STATUS: " .. statusText,
	"User: " .. LocalPlayer.Name .. " (" .. uid .. ")",
	"Executor: " .. execName,
	"LockCheck (No Key): HTTP " .. tostring(lockCode) .. " | " .. lockBody,
	"Proxy GET: HTTP " .. tostring(getCode) .. " | " .. getBody,
	"Proxy PUT: HTTP " .. tostring(putCode) .. " | " .. putBody,
}, "\n")

print("=== ZAYN PROXY TEST ===\n" .. report)
if setclipboard then pcall(setclipboard, report) end

-- Popup UI
local guiParent = (type(gethui) == "function" and pcall(gethui) and gethui()) or game:GetService("CoreGui") or LocalPlayer:WaitForChild("PlayerGui")
if guiParent:FindFirstChild("ZaynProxyTestGUI") then guiParent.ZaynProxyTestGUI:Destroy() end

local sg = Instance.new("ScreenGui", guiParent)
sg.Name = "ZaynProxyTestGUI"
sg.ResetOnSpawn = false

local f = Instance.new("Frame", sg)
f.Size = UDim2.new(0, 340, 0, 230)
f.Position = UDim2.new(0.5, -170, 0.5, -115)
f.BackgroundColor3 = Color3.fromRGB(14, 14, 24)
Instance.new("UICorner", f).CornerRadius = UDim.new(0, 10)
local st = Instance.new("UIStroke", f)
st.Color = isFixed and Color3.fromRGB(16, 210, 140) or Color3.fromRGB(235, 55, 78)
st.Thickness = 1.6

local ttl = Instance.new("TextLabel", f)
ttl.Size = UDim2.new(1, -36, 0, 28)
ttl.Position = UDim2.new(0, 10, 0, 4)
ttl.BackgroundTransparency = 1
ttl.Font = Enum.Font.GothamBold
ttl.TextSize = 11
ttl.TextColor3 = isFixed and Color3.fromRGB(16, 235, 155) or Color3.fromRGB(255, 85, 105)
ttl.TextXAlignment = Enum.TextXAlignment.Left
ttl.Text = statusText

local xBtn = Instance.new("TextButton", f)
xBtn.Size = UDim2.new(0, 24, 0, 22)
xBtn.Position = UDim2.new(1, -28, 0, 6)
xBtn.BackgroundColor3 = Color3.fromRGB(190, 42, 64)
xBtn.Font = Enum.Font.GothamBold
xBtn.TextSize = 10
xBtn.TextColor3 = Color3.fromRGB(255, 255, 255)
xBtn.Text = "X"
Instance.new("UICorner", xBtn).CornerRadius = UDim.new(0, 6)
xBtn.MouseButton1Click:Connect(function() sg:Destroy() end)

local box = Instance.new("TextBox", f)
box.Size = UDim2.new(1, -16, 1, -74)
box.Position = UDim2.new(0, 8, 0, 34)
box.BackgroundColor3 = Color3.fromRGB(8, 8, 16)
box.Font = Enum.Font.Code
box.TextSize = 9
box.TextColor3 = Color3.fromRGB(225, 235, 255)
box.TextXAlignment = Enum.TextXAlignment.Left
box.TextYAlignment = Enum.TextYAlignment.Top
box.TextWrapped = true
box.MultiLine = true
box.ClearTextOnFocus = false
box.TextEditable = false
box.Text = report
Instance.new("UICorner", box).CornerRadius = UDim.new(0, 6)

local cBtn = Instance.new("TextButton", f)
cBtn.Size = UDim2.new(1, -16, 0, 28)
cBtn.Position = UDim2.new(0, 8, 1, -34)
cBtn.BackgroundColor3 = isFixed and Color3.fromRGB(16, 185, 125) or Color3.fromRGB(135, 62, 245)
cBtn.Font = Enum.Font.GothamBold
cBtn.TextSize = 10
cBtn.TextColor3 = Color3.fromRGB(255, 255, 255)
cBtn.Text = "COPY REPORT"
Instance.new("UICorner", cBtn).CornerRadius = UDim.new(0, 6)
cBtn.MouseButton1Click:Connect(function()
	if setclipboard then pcall(setclipboard, report) end
	cBtn.Text = "COPIED! SEND TO ZAYN"
end)
