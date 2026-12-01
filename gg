local Players = game:GetService("Players")
local HttpService = game:GetService("HttpService")

local LocalPlayer = Players.LocalPlayer
local DB_BASE = "https://maybe-c8f31-ugswub-swnnkwn-wj-default-rtdb.asia-southeast1.firebasedatabase.app"
local DIAG_NODE = "/zayn_diag_probe"

local function detectHttpFn()
	if type(request) == "function" then return "request", request end
	if type(http_request) == "function" then return "http_request", http_request end
	if type(syn) == "table" and type(syn.request) == "function" then return "syn.request", syn.request end
	if type(http) == "table" and type(http.request) == "function" then return "http.request", http.request end
	return "NONE", nil
end

local function copyToClipboard(str)
	local fns = {
		setclipboard,
		toclipboard,
		set_clipboard,
		(type(Clipboard) == "table" and Clipboard.set),
	}
	for _, fn in ipairs(fns) do
		if type(fn) == "function" then
			local ok = pcall(fn, str)
			if ok then return true end
		end
	end
	return false
end

local function callHttp(fnName, fn, method, url, bodyStr, extraHeaders)
	method = tostring(method or "GET"):upper()
	local headers = {
		["Content-Type"] = "application/json",
		["Accept"] = "application/json",
	}
	if type(extraHeaders) == "table" then
		for k, v in pairs(extraHeaders) do
			headers[k] = v
		end
	end

	local t0 = os.clock()
	if type(fn) == "function" then
		local reqObj = {
			Url = url,
			Method = method,
			Headers = headers,
		}
		if bodyStr ~= nil and method ~= "GET" and method ~= "HEAD" then
			reqObj.Body = tostring(bodyStr)
		end

		local ok, res = pcall(fn, reqObj)
		local ms = math.floor((os.clock() - t0) * 1000)

		if not ok then
			return false, 0, ms, "pcall_err: " .. tostring(res)
		end
		if type(res) ~= "table" then
			return false, 0, ms, "non_table_res: " .. tostring(res)
		end

		local code = tonumber(res.StatusCode or res.Status or res.status_code or res.code or 0) or 0
		local body = tostring(res.Body or res.body or "")
		if code == 0 and body ~= "" then
			code = 200
		end
		return (code >= 200 and code < 300), code, ms, body
	end

	if method == "GET" then
		local okGet, out = pcall(function()
			return game:HttpGet(url)
		end)
		local ms = math.floor((os.clock() - t0) * 1000)
		if okGet and type(out) == "string" then
			return true, 200, ms, out
		end
		return false, 0, ms, "HttpGet_err: " .. tostring(out)
	end

	return false, 0, 0, "no_http_fn"
end

local function buildUi()
	local playerGui = LocalPlayer:WaitForChild("PlayerGui")
	local old = playerGui:FindFirstChild("ZaynFirebaseAutoDiagGui")
	if old then old:Destroy() end

	local gui = Instance.new("ScreenGui")
	gui.Name = "ZaynFirebaseAutoDiagGui"
	gui.ResetOnSpawn = false
	gui.Parent = playerGui

	local main = Instance.new("Frame")
	main.Size = UDim2.new(0, 420, 0, 310)
	main.Position = UDim2.new(0.5, -210, 0.5, -155)
	main.BackgroundColor3 = Color3.fromRGB(14, 16, 24)
	main.BorderSizePixel = 0
	main.Active = true
	main.Draggable = true
	main.Parent = gui

	local corner = Instance.new("UICorner")
	corner.CornerRadius = UDim.new(0, 10)
	corner.Parent = main

	local title = Instance.new("TextLabel")
	title.Size = UDim2.new(1, -180, 0, 34)
	title.Position = UDim2.new(0, 12, 0, 6)
	title.BackgroundTransparency = 1
	title.Text = "ZAYN FIREBASE AUTO REPORT"
	title.TextColor3 = Color3.fromRGB(240, 245, 255)
	title.TextXAlignment = Enum.TextXAlignment.Left
	title.Font = Enum.Font.GothamBold
	title.TextSize = 13
	title.Parent = main

	local copyBtn = Instance.new("TextButton")
	copyBtn.Size = UDim2.new(0, 96, 0, 28)
	copyBtn.Position = UDim2.new(1, -162, 0, 9)
	copyBtn.BackgroundColor3 = Color3.fromRGB(0, 132, 255)
	copyBtn.Text = "COPY ALL"
	copyBtn.TextColor3 = Color3.new(1, 1, 1)
	copyBtn.Font = Enum.Font.GothamBold
	copyBtn.TextSize = 11
	copyBtn.BorderSizePixel = 0
	copyBtn.Parent = main

	local copyCorner = Instance.new("UICorner")
	copyCorner.CornerRadius = UDim.new(0, 6)
	copyCorner.Parent = copyBtn

	local closeBtn = Instance.new("TextButton")
	closeBtn.Size = UDim2.new(0, 54, 0, 28)
	closeBtn.Position = UDim2.new(1, -60, 0, 9)
	closeBtn.BackgroundColor3 = Color3.fromRGB(190, 45, 65)
	closeBtn.Text = "CLOSE"
	closeBtn.TextColor3 = Color3.new(1, 1, 1)
	closeBtn.Font = Enum.Font.GothamBold
	closeBtn.TextSize = 11
	closeBtn.BorderSizePixel = 0
	closeBtn.Parent = main

	local closeCorner = Instance.new("UICorner")
	closeCorner.CornerRadius = UDim.new(0, 6)
	closeCorner.Parent = closeBtn

	-- Selectable TextBox so user can click & copy manually even without clipboard API
	local reportBox = Instance.new("TextBox")
	reportBox.Size = UDim2.new(1, -24, 1, -54)
	reportBox.Position = UDim2.new(0, 12, 0, 44)
	reportBox.BackgroundColor3 = Color3.fromRGB(22, 25, 36)
	reportBox.TextColor3 = Color3.fromRGB(225, 235, 250)
	reportBox.ClearTextOnFocus = false
	reportBox.MultiLine = true
	reportBox.TextEditable = false
	reportBox.TextXAlignment = Enum.TextXAlignment.Left
	reportBox.TextYAlignment = Enum.TextYAlignment.Top
	reportBox.TextWrapped = true
	reportBox.Font = Enum.Font.Code
	reportBox.TextSize = 11
	reportBox.Text = "Auto-running Firebase checks..."
	reportBox.BorderSizePixel = 0
	reportBox.Parent = main

	local boxCorner = Instance.new("UICorner")
	boxCorner.CornerRadius = UDim.new(0, 8)
	boxCorner.Parent = reportBox

	copyBtn.MouseButton1Click:Connect(function()
		local okClip = copyToClipboard(reportBox.Text)
		if okClip then
			copyBtn.Text = "COPIED!"
		else
			reportBox:CaptureFocus()
			copyBtn.Text = "SELECT BOX"
		end
		task.delay(1.5, function()
			if copyBtn and copyBtn.Parent then
				copyBtn.Text = "COPY ALL"
			end
		end)
	end)

	closeBtn.MouseButton1Click:Connect(function()
		gui:Destroy()
	end)

	return reportBox
end

local function runAutoDiag(reportBox)
	local lines = {}
	local function add(s)
		table.insert(lines, tostring(s))
		reportBox.Text = table.concat(lines, "\n")
	end

	local fnName, fn = detectHttpFn()
	local uid = tostring(LocalPlayer and LocalPlayer.UserId or 0)
	local uname = tostring(LocalPlayer and LocalPlayer.Name or "unknown")
	local probeUrl = DB_BASE .. DIAG_NODE .. "/" .. uid .. ".json"
	local chatListUrl = DB_BASE .. DIAG_NODE .. "/chat_probe.json"

	add("=== ZAYN DIRECT FIREBASE AUTO DIAG ===")
	add("User: " .. uname .. " (" .. uid .. ")")
	add("Executor HTTP FN: " .. fnName)
	add("DB URL: " .. DB_BASE)
	add("--------------------------------------")

	-- 1. Test GET
	local gOk, gCode, gMs, gBody = callHttp(fnName, fn, "GET", probeUrl)
	add(string.format("[1] GET user node -> ok=%s | code=%d | %dms | body=%s", tostring(gOk), gCode, gMs, string.sub(gBody, 1, 90)))

	-- Sample payload
	local sampleJson = HttpService:JSONEncode({
		user = uname,
		userId = LocalPlayer and LocalPlayer.UserId or 0,
		msg = "auto_probe_ok",
		ts = os.time(),
	})

	-- 2. Test PUT
	local pOk, pCode, pMs, pBody = callHttp(fnName, fn, "PUT", probeUrl, sampleJson)
	add(string.format("[2] PUT user node -> ok=%s | code=%d | %dms | body=%s", tostring(pOk), pCode, pMs, string.sub(pBody, 1, 90)))

	-- 3. Test PATCH
	local paJson = HttpService:JSONEncode({ lastTouch = os.time() })
	local paOk, paCode, paMs, paBody = callHttp(fnName, fn, "PATCH", probeUrl, paJson)
	add(string.format("[3] PATCH user node -> ok=%s | code=%d | %dms | body=%s", tostring(paOk), paCode, paMs, string.sub(paBody, 1, 90)))

	-- 4. Test POST (chat push style)
	local poOk, poCode, poMs, poBody = callHttp(fnName, fn, "POST", chatListUrl, sampleJson)
	add(string.format("[4] POST chat_probe -> ok=%s | code=%d | %dms | body=%s", tostring(poOk), poCode, poMs, string.sub(poBody, 1, 90)))

	-- 5. Test POST + X-HTTP-Method-Override: PUT
	local ovOk, ovCode, ovMs, ovBody = callHttp(fnName, fn, "POST", probeUrl, sampleJson, {
		["X-HTTP-Method-Override"] = "PUT",
	})
	add(string.format("[5] POST+Override(PUT) -> ok=%s | code=%d | %dms | body=%s", tostring(ovOk), ovCode, ovMs, string.sub(ovBody, 1, 90)))

	-- 6. Read back chat_probe
	local rOk, rCode, rMs, rBody = callHttp(fnName, fn, "GET", chatListUrl)
	add(string.format("[6] GET chat_probe -> ok=%s | code=%d | %dms | len=%d", tostring(rOk), rCode, rMs, #tostring(rBody)))

	-- Cleanup test probe node (best effort)
	callHttp(fnName, fn, "DELETE", probeUrl)
	callHttp(fnName, fn, "DELETE", chatListUrl)

	add("--------------------------------------")
	if (pOk or paOk or poOk or ovOk) and gOk then
		add("RESULT: Direct Firebase READ + WRITE WORKING!")
	elseif gOk and not (pOk or paOk or poOk or ovOk) then
		add("RESULT: GET works, WRITE blocked (401/null/0).")
	else
		add("RESULT: Check status codes above for exact block.")
	end
	add("Tip: Click COPY ALL or click inside box to copy.")
end

local box = buildUi()
task.spawn(function()
	runAutoDiag(box)
end)
