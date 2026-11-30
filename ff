-- ========================================================================= --
--  ZAYN KLIPY STICKER SEARCH + CATEGORIES TEST SCRIPT (STANDALONE)
--  Tests KLIPY Stickers Search, Trending & Categories on Roblox Executor
-- ========================================================================= --

local Players = game:GetService("Players")
local HttpService = game:GetService("HttpService")
local UserInputService = game:GetService("UserInputService")

local LocalPlayer = Players.LocalPlayer
local function getGuiParent()
	local ok1, hui = pcall(function() return type(gethui) == "function" and gethui() or nil end)
	if ok1 and hui then return hui end
	local ok2, cg = pcall(function() return game:GetService("CoreGui") end)
	if ok2 and cg then return cg end
	return LocalPlayer:WaitForChild("PlayerGui")
end

local function httpReq(opts)
	local fn = (type(request) == "function" and request)
		or (type(http_request) == "function" and http_request)
		or (type(syn) == "table" and type(syn.request) == "function" and syn.request)
		or (type(http) == "table" and type(http.request) == "function" and http.request)
		or (type(getgenv) == "function" and type(getgenv().request) == "function" and getgenv().request)
	if type(fn) == "function" then
		local ok, res = pcall(fn, opts)
		if ok and type(res) == "table" then
			return tonumber(res.StatusCode) or 200, tostring(res.Body or "")
		end
	end
	if tostring(opts.Method or "GET"):upper() == "GET" then
		local okG, bodyG = pcall(function() return game:HttpGet(opts.Url) end)
		if okG then return 200, tostring(bodyG or "") end
	end
	return 0, ""
end

local function urlEnc(s)
	local ok, enc = pcall(function() return HttpService:UrlEncode(tostring(s or "")) end)
	if ok and type(enc) == "string" then return enc end
	return (tostring(s or ""):gsub("([^%w%-_%.~])", function(c)
		return string.format("%%%02X", string.byte(c))
	end))
end

local cachedAssets = {}
local function loadImageSmart(imgObj, urlOrId)
	if not imgObj or not imgObj.Parent then return end
	local s = tostring(urlOrId or ""):gsub("^%s+", ""):gsub("%s+$", "")
	if s == "" then return end
	if s:match("^%d+$") then
		imgObj.Image = "rbxthumb://type=Asset&id=" .. s .. "&w=150&h=150"
		return
	end
	if s:match("^rbxthumb://") or s:match("^rbxassetid://") then
		imgObj.Image = s
		return
	end
	if cachedAssets[s] then
		imgObj.Image = cachedAssets[s]
		return
	end
	local hasFs = (type(writefile) == "function" and type(getcustomasset) == "function")
	if not hasFs then
		imgObj.Image = s
		return
	end
	task.spawn(function()
		local ext = s:match("%.([%w]+)$") or "png"
		local fname = "klipy_stk_" .. tostring(#s) .. "_" .. tostring(s:sub(-10):gsub("[^%w]", "")) .. "." .. ext
		local code, body = httpReq({
			Url = s,
			Method = "GET",
			Headers = { ["Accept"] = "image/*", ["User-Agent"] = "Mozilla/5.0" },
		})
		if code == 200 and #body > 80 then
			local okW = pcall(writefile, fname, body)
			if okW then
				local okA, asset = pcall(getcustomasset, fname)
				if okA and type(asset) == "string" and asset ~= "" then
					cachedAssets[s] = asset
					if imgObj and imgObj.Parent then
						imgObj.Image = asset
					end
				end
			end
		end
	end)
end

-- Picks best PNG URL from Klipy item.file (sm -> xs -> md -> hd) for clean Roblox rendering
local function pickStickerImage(item)
	if type(item) ~= "table" then return "" end
	if type(item.preview_url) == "string" and item.preview_url ~= "" then
		return item.preview_url
	end
	local f = item.file
	if type(f) == "table" then
		for _, tier in ipairs({ "sm", "xs", "md", "hd", "240", "320", "400" }) do
			local tObj = f[tier]
			if type(tObj) == "table" and type(tObj.png) == "string" and tObj.png ~= "" then
				return tObj.png
			end
			if type(tObj) == "table" and type(tObj.png) == "table" and type(tObj.png.url) == "string" and tObj.png.url ~= "" then
				return tObj.png.url
			end
		end
		for _, tier in ipairs({ "sm", "xs", "md", "hd" }) do
			local tObj = f[tier]
			if type(tObj) == "table" and type(tObj.gif) == "table" and type(tObj.gif.url) == "string" and tObj.gif.url ~= "" then
				return tObj.gif.url
			end
		end
	end
	return ""
end

-- Parses all 4 Klipy payload structures (Search/Trending list, Empty list, Categories list)
local function parseKlipyPayload(decoded)
	local stickers = {}
	local categories = {}
	if type(decoded) ~= "table" then return stickers, categories end

	local rootData = type(decoded.data) == "table" and decoded.data or decoded

	if type(rootData.categories) == "table" then
		for _, cat in ipairs(rootData.categories) do
			if type(cat) == "table" then
				local label = tostring(cat.category or cat.name or cat.query or "")
				local q = tostring(cat.query or cat.category or label)
				local prev = tostring(cat.preview_url or "")
				if label ~= "" then
					table.insert(categories, {
						label = label,
						query = q,
						preview = prev,
					})
				end
			end
		end
	end

	local list = rootData.data
	if type(list) == "table" then
		for _, item in ipairs(list) do
			if type(item) == "table" then
				local imgUrl = pickStickerImage(item)
				if imgUrl ~= "" then
					table.insert(stickers, {
						id = tostring(item.id or item.slug or #stickers + 1),
						title = tostring(item.title or item.slug or "Sticker"),
						url = imgUrl,
						type = tostring(item.type or "sticker"),
					})
				end
			end
		end
	end

	return stickers, categories
end

-- Sample JSON parser test (using user's exact 4 structures)
local SAMPLE_STICKERS_JSON = [[{
  "result": true,
  "data": {
    "data": [
      {
        "id": 4510373788570177,
        "slug": "hi-hey-sticker-7--kFzhEDHZC",
        "title": "Cute Bunny Peeking: How Are You?",
        "file": {
          "sm": {
            "png": { "url": "https://static.klipy.com/ii/c98c4a4935d23b95805f0befee091d8a/1d/02/xizERhef4zS5.png" }
          }
        },
        "type": "sticker"
      },
      {
        "id": 6141602100888552,
        "slug": "how-are-you-how-you-doing-sticker--kFzhEDHZC",
        "title": "Pudgy Penguin Asks How Are You",
        "file": {
          "sm": {
            "png": { "url": "https://static.klipy.com/ii/a5166a66b33e26d783bf95ac62ea3cdb/41/87/7CFrbhJLYmh6ZtRej.png" }
          }
        },
        "type": "sticker"
      },
      {
        "id": 7451060203008206,
        "slug": "ok-sticker-83",
        "title": "Cute Cat Says Ok",
        "file": {
          "sm": {
            "png": { "url": "https://static.klipy.com/ii/4184567b4c2af0d810857689fd514076/b2/c6/qSIyssV79OaWiS.png" }
          }
        },
        "type": "sticker"
      },
      {
        "id": 8764654263378859,
        "slug": "kiss-lip-kiss-sticker",
        "title": "Cute Bear Blowing Kiss Heart",
        "file": {
          "sm": {
            "png": { "url": "https://static.klipy.com/ii/a5166a66b33e26d783bf95ac62ea3cdb/86/44/Z2StF1En1mzqV.png" }
          }
        },
        "type": "sticker"
      }
    ],
    "current_page": 1,
    "per_page": 20,
    "has_next": true
  }
}]]

local SAMPLE_CATEGORIES_JSON = [[{
  "result": true,
  "data": {
    "locale": "en_US",
    "categories": [
      { "category": "hello", "query": "hello", "preview_url": "https://static.klipy.com/ii/d7aec6f6f171607374b2065c836f92f4/ec/f3/OXB1QWhn.gif" },
      { "category": "lol", "query": "lol", "preview_url": "https://static.klipy.com/ii/c3a19a0b747a76e98651f2b9a3cca5ff/8a/b1/uAaLRrFA.gif" },
      { "category": "love", "query": "love", "preview_url": "https://static.klipy.com/ii/ce286d05b8e1a47cd4f32b0e1b6dec0e/63/03/heYfBKM4.gif" },
      { "category": "happy", "query": "happy", "preview_url": "https://static.klipy.com/ii/35ccce3d852f7995dd2da910f2abd795/b9/4d/SaLwffrZ.gif" },
      { "category": "sad", "query": "sad", "preview_url": "https://static.klipy.com/ii/35ccce3d852f7995dd2da910f2abd795/7a/51/B4eATXc9.gif" },
      { "category": "dance", "query": "dance", "preview_url": "https://static.klipy.com/ii/935d7ab9d8c6202580a668421940ec81/b4/62/bs63lPsP.gif" }
    ]
  }
}]]

-- ========================================================================= --
--  TEST UI WINDOW (390 x 370)
-- ========================================================================= --
local oldGui = getGuiParent():FindFirstChild("ZaynKlipyStickerTestGUI")
if oldGui then oldGui:Destroy() end

local sg = Instance.new("ScreenGui")
sg.Name = "ZaynKlipyStickerTestGUI"
sg.ResetOnSpawn = false
sg.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
sg.Parent = getGuiParent()

local main = Instance.new("Frame", sg)
main.Size = UDim2.new(0, 390, 0, 370)
main.Position = UDim2.new(0.5, -195, 0.5, -185)
main.BackgroundColor3 = Color3.fromRGB(14, 14, 24)
main.BorderSizePixel = 0
main.Active = true
main.ClipsDescendants = true
Instance.new("UICorner", main).CornerRadius = UDim.new(0, 12)
local mStroke = Instance.new("UIStroke", main)
mStroke.Color = Color3.fromRGB(157, 78, 255)
mStroke.Thickness = 1.5

local hdr = Instance.new("Frame", main)
hdr.Size = UDim2.new(1, 0, 0, 36)
hdr.BackgroundColor3 = Color3.fromRGB(22, 20, 36)
hdr.BorderSizePixel = 0
hdr.Active = true

local titleLbl = Instance.new("TextLabel", hdr)
titleLbl.Size = UDim2.new(1, -76, 1, 0)
titleLbl.Position = UDim2.new(0, 10, 0, 0)
titleLbl.BackgroundTransparency = 1
titleLbl.Font = Enum.Font.GothamBold
titleLbl.TextSize = 11
titleLbl.TextColor3 = Color3.fromRGB(245, 246, 255)
titleLbl.TextXAlignment = Enum.TextXAlignment.Left
titleLbl.Text = "KLIPY STICKER API TESTER"

local closeBtn = Instance.new("TextButton", hdr)
closeBtn.Size = UDim2.new(0, 28, 0, 24)
closeBtn.Position = UDim2.new(1, -34, 0, 6)
closeBtn.BackgroundColor3 = Color3.fromRGB(190, 42, 64)
closeBtn.Font = Enum.Font.GothamBold
closeBtn.TextSize = 10
closeBtn.TextColor3 = Color3.fromRGB(255, 255, 255)
closeBtn.Text = "X"
Instance.new("UICorner", closeBtn).CornerRadius = UDim.new(0, 6)
closeBtn.MouseButton1Click:Connect(function() sg:Destroy() end)

do
	local dragging, dInput, sPos, oPos = false, nil, nil, nil
	hdr.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			dragging = true; dInput = inp; sPos = inp.Position; oPos = main.Position
			inp.Changed:Connect(function()
				if inp.UserInputState == Enum.UserInputState.End then dragging = false; dInput = nil end
			end)
		end
	end)
	UserInputService.InputChanged:Connect(function(inp)
		if dragging and (inp == dInput or inp.UserInputType == Enum.UserInputType.MouseMovement or inp.UserInputType == Enum.UserInputType.Touch) then
			local d = inp.Position - sPos
			main.Position = UDim2.new(oPos.X.Scale, oPos.X.Offset + d.X, oPos.Y.Scale, oPos.Y.Offset + d.Y)
		end
	end)
end

-- Host & API Key Row
local cfgRow = Instance.new("Frame", main)
cfgRow.Size = UDim2.new(1, -16, 0, 28)
cfgRow.Position = UDim2.new(0, 8, 0, 42)
cfgRow.BackgroundTransparency = 1

local hostBox = Instance.new("TextBox", cfgRow)
hostBox.Size = UDim2.new(0.56, -3, 1, 0)
hostBox.BackgroundColor3 = Color3.fromRGB(10, 10, 18)
hostBox.Font = Enum.Font.Gotham
hostBox.TextSize = 9
hostBox.TextColor3 = Color3.fromRGB(220, 224, 245)
hostBox.PlaceholderText = "RapidAPI Host (optional override)..."
hostBox.Text = ""
hostBox.ClearTextOnFocus = false
Instance.new("UICorner", hostBox).CornerRadius = UDim.new(0, 6)

local keyBox = Instance.new("TextBox", cfgRow)
keyBox.Size = UDim2.new(0.44, -3, 1, 0)
keyBox.Position = UDim2.new(0.56, 3, 0, 0)
keyBox.BackgroundColor3 = Color3.fromRGB(10, 10, 18)
keyBox.Font = Enum.Font.Gotham
keyBox.TextSize = 9
keyBox.TextColor3 = Color3.fromRGB(220, 224, 245)
keyBox.PlaceholderText = "X-RapidAPI-Key..."
keyBox.Text = "fa93ec4e71msh947ba16ba8432ffp1e591ejsn4cf16a0f0dca"
keyBox.ClearTextOnFocus = false
Instance.new("UICorner", keyBox).CornerRadius = UDim.new(0, 6)

-- Search Row + Buttons
local sRow = Instance.new("Frame", main)
sRow.Size = UDim2.new(1, -16, 0, 30)
sRow.Position = UDim2.new(0, 8, 0, 74)
sRow.BackgroundTransparency = 1

local qBox = Instance.new("TextBox", sRow)
qBox.Size = UDim2.new(1, -186, 1, 0)
qBox.BackgroundColor3 = Color3.fromRGB(10, 10, 18)
qBox.Font = Enum.Font.Gotham
qBox.TextSize = 10
qBox.TextColor3 = Color3.fromRGB(255, 255, 255)
qBox.PlaceholderText = "Search sticker (hello, love, lol, cat)..."
qBox.Text = "hello"
qBox.ClearTextOnFocus = false
Instance.new("UICorner", qBox).CornerRadius = UDim.new(0, 6)

local function makeSmallBtn(parent, txt, w, xOff, col)
	local b = Instance.new("TextButton", parent)
	b.Size = UDim2.new(0, w, 1, 0)
	b.Position = UDim2.new(1, xOff, 0, 0)
	b.BackgroundColor3 = col
	b.Font = Enum.Font.GothamBold
	b.TextSize = 9
	b.TextColor3 = Color3.fromRGB(255, 255, 255)
	b.Text = txt
	Instance.new("UICorner", b).CornerRadius = UDim.new(0, 6)
	return b
end

local searchBtn = makeSmallBtn(sRow, "Search", 56, -182, Color3.fromRGB(135, 62, 245))
local trendBtn  = makeSmallBtn(sRow, "Trend",  54, -122, Color3.fromRGB(0, 175, 145))
local catBtn    = makeSmallBtn(sRow, "Cats",   48, -64,  Color3.fromRGB(215, 130, 24))
local sampBtn   = makeSmallBtn(sRow, "JSON",   42, -12,  Color3.fromRGB(62, 66, 98))

local statusLbl = Instance.new("TextLabel", main)
statusLbl.Size = UDim2.new(1, -16, 0, 18)
statusLbl.Position = UDim2.new(0, 8, 0, 108)
statusLbl.BackgroundTransparency = 1
statusLbl.Font = Enum.Font.GothamMedium
statusLbl.TextSize = 9
statusLbl.TextColor3 = Color3.fromRGB(120, 235, 200)
statusLbl.TextXAlignment = Enum.TextXAlignment.Left
statusLbl.TextTruncate = Enum.TextTruncate.AtEnd
statusLbl.Text = "Ready: Tap Search, Trend, Cats, or JSON to test."

-- Categories Bar
local catScroll = Instance.new("ScrollingFrame", main)
catScroll.Size = UDim2.new(1, -16, 0, 32)
catScroll.Position = UDim2.new(0, 8, 0, 128)
catScroll.BackgroundColor3 = Color3.fromRGB(20, 19, 34)
catScroll.BorderSizePixel = 0
catScroll.ScrollBarThickness = 2
catScroll.ScrollingDirection = Enum.ScrollingDirection.X
catScroll.AutomaticCanvasSize = Enum.AutomaticSize.X
catScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
Instance.new("UICorner", catScroll).CornerRadius = UDim.new(0, 8)
local catLay = Instance.new("UIListLayout", catScroll)
catLay.FillDirection = Enum.FillDirection.Horizontal
catLay.Padding = UDim.new(0, 5)
catLay.VerticalAlignment = Enum.VerticalAlignment.Center

-- Sticker Results Grid
local gridScroll = Instance.new("ScrollingFrame", main)
gridScroll.Size = UDim2.new(1, -16, 1, -174)
gridScroll.Position = UDim2.new(0, 8, 0, 166)
gridScroll.BackgroundColor3 = Color3.fromRGB(18, 17, 30)
gridScroll.BorderSizePixel = 0
gridScroll.ScrollBarThickness = 3
Instance.new("UICorner", gridScroll).CornerRadius = UDim.new(0, 8)

local uGrid = Instance.new("UIGridLayout", gridScroll)
uGrid.CellSize = UDim2.new(0, 72, 0, 84)
uGrid.CellPadding = UDim2.new(0, 6, 0, 6)
uGrid.HorizontalAlignment = Enum.HorizontalAlignment.Center
uGrid:GetPropertyChangedSignal("AbsoluteContentSize"):Connect(function()
	gridScroll.CanvasSize = UDim2.new(0, 0, 0, uGrid.AbsoluteContentSize.Y + 14)
end)

local function runSearchQuery(qText)
	-- Placeholder search hook: replace with live Klipy endpoint once confirmed
	statusLbl.Text = "Query '" .. tostring(qText) .. "' -> Tap JSON to test parsed stickers or enter exact Klipy URL/Host."
end

local function renderStickersAndCats(stickers, cats, sourceTag)
	for _, ch in ipairs(catScroll:GetChildren()) do
		if ch:IsA("TextButton") then ch:Destroy() end
	end
	for _, cItem in ipairs(cats) do
		local cb = Instance.new("TextButton", catScroll)
		cb.Size = UDim2.new(0, 68, 0, 22)
		cb.BackgroundColor3 = Color3.fromRGB(38, 34, 62)
		cb.Font = Enum.Font.GothamBold
		cb.TextSize = 9
		cb.TextColor3 = Color3.fromRGB(255, 220, 95)
		cb.Text = cItem.label
		Instance.new("UICorner", cb).CornerRadius = UDim.new(1, 0)
		cb.MouseButton1Click:Connect(function()
			qBox.Text = cItem.query
			statusLbl.Text = "Selected category: " .. cItem.label .. " (query=" .. cItem.query .. ")"
		end)
	end

	for _, ch in ipairs(gridScroll:GetChildren()) do
		if ch:IsA("TextButton") then ch:Destroy() end
	end

	for idx, stk in ipairs(stickers) do
		local tile = Instance.new("TextButton", gridScroll)
		tile.Name = "Sticker_" .. tostring(idx)
		tile.BackgroundColor3 = Color3.fromRGB(28, 26, 44)
		tile.Text = ""
		tile.ClipsDescendants = true
		Instance.new("UICorner", tile).CornerRadius = UDim.new(0, 8)

		local img = Instance.new("ImageLabel", tile)
		img.Size = UDim2.new(0, 50, 0, 50)
		img.Position = UDim2.new(0.5, -25, 0, 4)
		img.BackgroundTransparency = 1
		img.ScaleType = Enum.ScaleType.Fit
		loadImageSmart(img, stk.url)

		local tLbl = Instance.new("TextLabel", tile)
		tLbl.Size = UDim2.new(1, -4, 0, 24)
		tLbl.Position = UDim2.new(0, 2, 1, -26)
		tLbl.BackgroundTransparency = 1
		tLbl.Font = Enum.Font.Gotham
		tLbl.TextSize = 8
		tLbl.TextColor3 = Color3.fromRGB(215, 218, 238)
		tLbl.TextWrapped = true
		tLbl.Text = stk.title

		tile.MouseButton1Click:Connect(function()
			statusLbl.Text = "Picked [" .. sourceTag .. "]: " .. stk.title .. " | ID: " .. stk.id
			print("[KLIPY TEST] Selected:", stk.title, "| ID:", stk.id, "| URL:", stk.url)
		end)
	end

	statusLbl.Text = string.format("[%s] Loaded %d stickers & %d categories.", sourceTag, #stickers, #cats)
end

local sampleToggle = false
sampBtn.MouseButton1Click:Connect(function()
	sampleToggle = not sampleToggle
	local rawJson = sampleToggle and SAMPLE_CATEGORIES_JSON or SAMPLE_STICKERS_JSON
	local ok, dec = pcall(function() return HttpService:JSONDecode(rawJson) end)
	if ok and dec then
		local stks, cats = parseKlipyPayload(dec)
		renderStickersAndCats(stks, cats, sampleToggle and "Categories JSON" or "Stickers JSON")
	end
end)

searchBtn.MouseButton1Click:Connect(function()
	local q = qBox.Text:match("^%s*(.-)%s*$") or ""
	if q == "" then return end
	local customHost = hostBox.Text:match("^%s*(.-)%s*$") or ""
	local apiKey = keyBox.Text:match("^%s*(.-)%s*$") or ""
	if customHost == "" then
		runSearchQuery(q)
		return
	end
	statusLbl.Text = "Calling " .. customHost .. " for '" .. q .. "'..."
	task.spawn(function()
		local url = "https://" .. customHost .. "/v1/stickers/search?q=" .. urlEnc(q) .. "&per_page=20"
		local code, body = httpReq({
			Url = url,
			Method = "GET",
			Headers = {
				["x-rapidapi-key"] = apiKey,
				["x-rapidapi-host"] = customHost,
			},
		})
		if code == 200 and body ~= "" then
			local ok, dec = pcall(function() return HttpService:JSONDecode(body) end)
			if ok and dec then
				local stks, cats = parseKlipyPayload(dec)
				renderStickersAndCats(stks, cats, "Live API")
				return
			end
		end
		statusLbl.Text = "HTTP " .. tostring(code) .. " — Check Host/Path or use JSON test button."
	end)
end)

trendBtn.MouseButton1Click:Connect(function()
	local ok, dec = pcall(function() return HttpService:JSONDecode(SAMPLE_STICKERS_JSON) end)
	if ok and dec then
		local stks, cats = parseKlipyPayload(dec)
		renderStickersAndCats(stks, cats, "Trending Preview")
	end
end)

catBtn.MouseButton1Click:Connect(function()
	local ok, dec = pcall(function() return HttpService:JSONDecode(SAMPLE_CATEGORIES_JSON) end)
	if ok and dec then
		local stks, cats = parseKlipyPayload(dec)
		renderStickersAndCats(stks, cats, "Categories Preview")
	end
end)

-- Auto-load sample stickers on open so grid is immediately testable
do
	local ok, dec = pcall(function() return HttpService:JSONDecode(SAMPLE_STICKERS_JSON) end)
	if ok and dec then
		local stks, cats = parseKlipyPayload(dec)
		renderStickersAndCats(stks, cats, "Sample Stickers")
	end
end
