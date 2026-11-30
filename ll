-- ========================================================================= --
--  VOID EMPEROR — APOCALYPTIC GOD REALM PROFILE INTERFACE
--  STANDALONE ROBLOX LUA | SUPPORTED UI APIs ONLY | NO AVATAR MODIFICATION
-- ========================================================================= --

local Players = game:GetService("Players")
local TweenService = game:GetService("TweenService")
local RunService = game:GetService("RunService")
local UserInputService = game:GetService("UserInputService")

local LocalPlayer = Players.LocalPlayer
if not LocalPlayer then return end

-- ========================================================================= --
-- [SECTION 1 : SAFE GUI CONTAINER & CLEANUP REGISTRY]
-- ========================================================================= --
local function getSafeGuiParent()
	if type(gethui) == "function" then
		local ok, hui = pcall(gethui)
		if ok and hui then return hui end
	end
	local okCG, cg = pcall(function() return game:GetService("CoreGui") end)
	if okCG and cg then return cg end
	return LocalPlayer:WaitForChild("PlayerGui")
end

local GUI_PARENT = getSafeGuiParent()
local GUI_NAME = "VoidEmperor_ApocalypticGodRealm_UI"

local existing = GUI_PARENT:FindFirstChild(GUI_NAME)
if existing then existing:Destroy() end

local Conns = {}
local function track(conn)
	if conn then table.insert(Conns, conn) end
	return conn
end

-- ========================================================================= --
-- [SECTION 2 : COLOR SYSTEM & TYPOGRAPHY TOKENS]
-- ========================================================================= --
local C = {
	Obsidian      = Color3.fromRGB(5, 5, 9),       -- #050509
	VoidBlack     = Color3.fromRGB(9, 6, 16),      -- #090610
	AbyssPurple   = Color3.fromRGB(22, 5, 34),     -- #160522
	DarkViolet    = Color3.fromRGB(49, 0, 82),     -- #310052
	ArcaneViolet  = Color3.fromRGB(130, 0, 255),   -- #8200FF
	PhantomPurple = Color3.fromRGB(179, 76, 255),  -- #B34CFF
	AncientGold   = Color3.fromRGB(232, 184, 74),  -- #E8B84A
	BurnishedGold = Color3.fromRGB(168, 121, 39),  -- #A87927
	SoulWhite     = Color3.fromRGB(244, 237, 255), -- #F4EDFF
	MutedSoul     = Color3.fromRGB(168, 154, 196),
	OnlineEmerald = Color3.fromRGB(36, 218, 148),
}

local T = {
	Fast   = TweenInfo.new(0.15, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
	Smooth = TweenInfo.new(0.30, Enum.EasingStyle.Quint, Enum.EasingDirection.Out),
	Slow   = TweenInfo.new(0.60, Enum.EasingStyle.Sine, Enum.EasingDirection.InOut),
}

-- ========================================================================= --
-- [SECTION 3 : STATE, COMPATIBILITY CHECK & ANIMATION REGISTRY]
-- ========================================================================= --
local State = {
	ActiveTab = "Overview",
	Quality = "ULTRA", -- "LOW" | "MEDIUM" | "ULTRA"
	FX = {
		VoidAwakening = true,
		SoulRain = true,
		GoldenCircuit = true,
		RiftDistortion = true,
		InscriptionGlow = true,
		EmperorEntrance = true,
	},
	ApocalypseActive = false,
	ApocalypseTimer = 0,
	ModeLabel = "Standalone Preview (Sample Data)",
}

local FXNodes = {
	SoulParticles = {},
	CircuitLines = {},
	RiftRings = {},
	Inscriptions = {},
	BorderGradients = {},
}

local function inspectOriginalProfile()
	local pg = LocalPlayer:FindFirstChildOfClass("PlayerGui")
	if not pg then return nil end
	for _, gui in ipairs(pg:GetChildren()) do
		if gui:IsA("ScreenGui") and gui.Name ~= GUI_NAME then
			if gui.Name:lower():find("profile") then
				return gui
			end
		end
	end
	return nil
end

local detectedUI = inspectOriginalProfile()
if detectedUI then
	State.ModeLabel = "Preview Mode (Detected: " .. detectedUI.Name .. " — Preserved)"
end

-- ========================================================================= --
-- [SECTION 4 : REUSABLE ARCHITECTURAL UI FUNCTIONS]
-- ========================================================================= --
local function makeCorner(parent, px)
	local cr = Instance.new("UICorner")
	cr.CornerRadius = UDim.new(0, px or 8)
	cr.Parent = parent
	return cr
end

local function makeStroke(parent, col, thick, trans)
	local st = Instance.new("UIStroke")
	st.Color = col or C.DarkViolet
	st.Thickness = thick or 1.2
	st.Transparency = trans or 0.2
	st.ApplyStrokeMode = Enum.ApplyStrokeMode.Border
	st.Parent = parent
	return st
end

local function makePad(parent, t, r, b, l)
	local p = Instance.new("UIPadding")
	p.PaddingTop = UDim.new(0, t or 10)
	p.PaddingRight = UDim.new(0, r or t or 10)
	p.PaddingBottom = UDim.new(0, b or t or 10)
	p.PaddingLeft = UDim.new(0, l or r or t or 10)
	p.Parent = parent
	return p
end

local function addGothicCorners(parent, z)
	local zIdx = z or (parent.ZIndex + 3)
	local specs = {
		{ x = 0, y = 0, ax = 0, ay = 0, ox = 3,  oy = 3,  len = 16, col = C.AncientGold },
		{ x = 1, y = 0, ax = 1, ay = 0, ox = -3, oy = 3,  len = 9,  col = C.PhantomPurple },
		{ x = 0, y = 1, ax = 0, ay = 1, ox = 3,  oy = -3, len = 9,  col = C.PhantomPurple },
		{ x = 1, y = 1, ax = 1, ay = 1, ox = -3, oy = -3, len = 16, col = C.AncientGold },
	}
	for _, s in ipairs(specs) do
		local h = Instance.new("Frame", parent)
		h.Size = UDim2.new(0, s.len, 0, 2)
		h.Position = UDim2.new(s.x, s.ox, s.y, s.oy)
		h.AnchorPoint = Vector2.new(s.ax, s.ay)
		h.BackgroundColor3 = s.col
		h.BorderSizePixel = 0
		h.ZIndex = zIdx

		local v = Instance.new("Frame", parent)
		v.Size = UDim2.new(0, 2, 0, s.len)
		v.Position = UDim2.new(s.x, s.ox, s.y, s.oy)
		v.AnchorPoint = Vector2.new(s.ax, s.ay)
		v.BackgroundColor3 = s.col
		v.BorderSizePixel = 0
		v.ZIndex = zIdx
	end
end

local function addOrnamentalSeparator(parent, order, z)
	local wrap = Instance.new("Frame", parent)
	wrap.Size = UDim2.new(1, 0, 0, 12)
	wrap.BackgroundTransparency = 1
	wrap.LayoutOrder = order or 0
	wrap.ZIndex = z or (parent.ZIndex + 1)

	local line = Instance.new("Frame", wrap)
	line.Size = UDim2.new(1, 0, 0, 1)
	line.Position = UDim2.fromScale(0, 0.5)
	line.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
	line.BackgroundTransparency = 0.2
	line.BorderSizePixel = 0
	line.ZIndex = wrap.ZIndex

	local g = Instance.new("UIGradient", line)
	g.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.0, C.Obsidian),
		ColorSequenceKeypoint.new(0.25, C.ArcaneViolet),
		ColorSequenceKeypoint.new(0.5, C.AncientGold),
		ColorSequenceKeypoint.new(0.75, C.ArcaneViolet),
		ColorSequenceKeypoint.new(1.0, C.Obsidian),
	})

	local glyph = Instance.new("TextLabel", wrap)
	glyph.Size = UDim2.fromOffset(22, 12)
	glyph.Position = UDim2.fromScale(0.5, 0.5)
	glyph.AnchorPoint = Vector2.new(0.5, 0.5)
	glyph.BackgroundColor3 = C.VoidBlack
	glyph.BorderSizePixel = 0
	glyph.Font = Enum.Font.GothamBold
	glyph.TextSize = 9
	glyph.TextColor3 = C.AncientGold
	glyph.Text = "❖"
	glyph.ZIndex = wrap.ZIndex + 1
	table.insert(FXNodes.Inscriptions, glyph)

	return wrap
end

local function addGoldenCircuit(parent, z)
	local track = Instance.new("Frame", parent)
	track.Name = "GoldenCircuitChannel"
	track.Size = UDim2.new(1, -24, 0, 2)
	track.Position = UDim2.new(0, 12, 0, 0)
	track.BackgroundColor3 = C.BurnishedGold
	track.BackgroundTransparency = 0.65
	track.BorderSizePixel = 0
	track.ClipsDescendants = true
	track.ZIndex = z or (parent.ZIndex + 2)

	local pulse = Instance.new("Frame", track)
	pulse.Size = UDim2.new(0.28, 0, 1, 0)
	pulse.Position = UDim2.new(-0.3, 0, 0, 0)
	pulse.BackgroundColor3 = C.AncientGold
	pulse.BorderSizePixel = 0
	pulse.ZIndex = track.ZIndex + 1

	local pg = Instance.new("UIGradient", pulse)
	pg.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0, 1),
		NumberSequenceKeypoint.new(0.5, 0),
		NumberSequenceKeypoint.new(1, 1),
	})

	table.insert(FXNodes.CircuitLines, { pulse = pulse, track = track, phase = math.random() * 5 })
	return track
end

local function createRealmPanel(parent, props)
	local p = Instance.new("Frame", parent)
	p.Name = props.Name or "VoidRealmPanel"
	p.Size = props.Size or UDim2.new(1, 0, 0, 0)
	if not props.FixedHeight then
		p.AutomaticSize = Enum.AutomaticSize.Y
	end
	p.BackgroundColor3 = props.Bg or C.VoidBlack
	p.BackgroundTransparency = props.Trans or 0.08
	p.BorderSizePixel = 0
	p.ClipsDescendants = true
	p.LayoutOrder = props.Order or 0
	p.ZIndex = props.Z or ((parent.ZIndex or 10) + 1)
	makeCorner(p, props.Radius or 10)

	local grad = Instance.new("UIGradient", p)
	grad.Rotation = 135
	grad.Color = ColorSequence.new(props.GradA or C.Obsidian, props.GradB or C.AbyssPurple)

	local st = makeStroke(p, Color3.fromRGB(255, 255, 255), props.StrokeThick or 1.3, 0.2)
	local stG = Instance.new("UIGradient", st)
	stG.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.0, C.DarkViolet),
		ColorSequenceKeypoint.new(0.45, C.ArcaneViolet),
		ColorSequenceKeypoint.new(0.55, C.AncientGold),
		ColorSequenceKeypoint.new(1.0, C.DarkViolet),
	})
	table.insert(FXNodes.BorderGradients, { grad = stG, speed = props.BorderSpeed or 26 })

	if props.GothicCorners ~= false then addGothicCorners(p, p.ZIndex + 3) end
	if props.Circuit ~= false then addGoldenCircuit(p, p.ZIndex + 2) end
	if props.Pad ~= false then makePad(p, props.PadY or 12, props.PadX or 14, props.PadY or 12, props.PadX or 14) end
	if props.UseList ~= false then
		local lay = Instance.new("UIListLayout", p)
		lay.Padding = UDim.new(0, props.Gap or 8)
		lay.SortOrder = Enum.SortOrder.LayoutOrder
	end

	return p
end

local function createRealmButton(parent, props)
	local isPrimary = (props.Variant == "primary")
	local btn = Instance.new("TextButton", parent)
	btn.Name = props.Name or "RealmBtn"
	btn.Size = props.Size or UDim2.new(0, 120, 0, 32)
	btn.Position = props.Pos or UDim2.new(0, 0, 0, 0)
	btn.AutoButtonColor = false
	btn.BorderSizePixel = 0
	btn.ClipsDescendants = true
	btn.Font = Enum.Font.GothamBold
	btn.TextSize = props.TextSize or 11
	btn.Text = tostring(props.Text or "ACTION")
	btn.LayoutOrder = props.Order or 0
	btn.ZIndex = props.Z or ((parent.ZIndex or 10) + 2)
	makeCorner(btn, 7)

	local st
	if isPrimary then
		btn.BackgroundColor3 = C.AncientGold
		btn.TextColor3 = C.Obsidian
		local g = Instance.new("UIGradient", btn)
		g.Rotation = 90
		g.Color = ColorSequence.new(C.AncientGold, C.BurnishedGold)
		st = makeStroke(btn, C.SoulWhite, 1.1, 0.45)
	else
		btn.BackgroundColor3 = C.Obsidian
		btn.TextColor3 = C.AncientGold
		st = makeStroke(btn, C.BurnishedGold, 1.1, 0.3)
	end

	local sc = Instance.new("UIScale", btn)
	sc.Scale = 1

	btn.MouseEnter:Connect(function()
		TweenService:Create(st, T.Fast, { Color = isPrimary and C.AncientGold or C.PhantomPurple, Transparency = 0.05 }):Play()
		if not isPrimary then
			TweenService:Create(btn, T.Fast, { BackgroundColor3 = C.AbyssPurple }):Play()
		end
	end)
	btn.MouseLeave:Connect(function()
		TweenService:Create(st, T.Fast, { Color = isPrimary and C.SoulWhite or C.BurnishedGold, Transparency = isPrimary and 0.45 or 0.3 }):Play()
		if not isPrimary then
			TweenService:Create(btn, T.Fast, { BackgroundColor3 = C.Obsidian }):Play()
		end
		TweenService:Create(sc, T.Fast, { Scale = 1 }):Play()
	end)
	btn.MouseButton1Down:Connect(function()
		TweenService:Create(sc, T.Fast, { Scale = 0.96 }):Play()
	end)
	btn.MouseButton1Up:Connect(function()
		TweenService:Create(sc, T.Fast, { Scale = 1 }):Play()
	end)

	if type(props.OnClick) == "function" then
		btn.MouseButton1Click:Connect(function() props.OnClick(btn) end)
	end
	return btn
end

local function playEmperorEntrance(container)
	if not State.FX.EmperorEntrance then return end
	local idx = 0
	for _, ch in ipairs(container:GetChildren()) do
		if ch:IsA("GuiObject") and ch.Visible then
			idx = idx + 1
			local sc = ch:FindFirstChild("EntranceScale") or Instance.new("UIScale", ch)
			sc.Name = "EntranceScale"
			sc.Scale = 0.95
			task.delay((idx - 1) * 0.05, function()
				if sc and sc.Parent then
					TweenService:Create(sc, T.Smooth, { Scale = 1 }):Play()
				end
			end)
		end
	end
end

-- ========================================================================= --
-- [SECTION 5 : MASTER WINDOW & CINEMATIC DIMENSIONAL BACKGROUND]
-- ========================================================================= --
local ScreenGui = Instance.new("ScreenGui")
ScreenGui.Name = GUI_NAME
ScreenGui.ResetOnSpawn = false
ScreenGui.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
ScreenGui.IgnoreGuiInset = true
ScreenGui.Parent = GUI_PARENT

local function computeBounds()
	local cam = workspace.CurrentCamera
	local vp = (cam and cam.ViewportSize) or Vector2.new(1280, 720)
	local w = math.clamp(math.floor(vp.X * 0.88), 340, 800)
	local h = math.clamp(math.floor(vp.Y * 0.85), 390, 590)
	return w, h
end

local winW, winH = computeBounds()

-- Standard Frame used instead of CanvasGroup to prevent black-screen rendering on emulators/mobile GPUs
local okCG = false
local rootContainer = Instance.new("Frame")

rootContainer.Name = "VoidEmperor_Window"
rootContainer.Size = UDim2.fromOffset(winW, winH)
rootContainer.Position = UDim2.fromScale(0.5, 0.5)
rootContainer.AnchorPoint = Vector2.new(0.5, 0.5)
rootContainer.BackgroundColor3 = C.Obsidian
rootContainer.BorderSizePixel = 0
rootContainer.ClipsDescendants = true
rootContainer.Active = true
rootContainer.ZIndex = 10
rootContainer.Parent = ScreenGui
makeCorner(rootContainer, 14)

local winStroke = makeStroke(rootContainer, Color3.fromRGB(255, 255, 255), 1.6, 0.12)
local winStrokeGrad = Instance.new("UIGradient", winStroke)
winStrokeGrad.Color = ColorSequence.new(C.ArcaneViolet, C.AncientGold)
table.insert(FXNodes.BorderGradients, { grad = winStrokeGrad, speed = 20 })

local winBgGrad = Instance.new("UIGradient", rootContainer)
winBgGrad.Rotation = 135
winBgGrad.Color = ColorSequence.new({
	ColorSequenceKeypoint.new(0.0, C.Obsidian),
	ColorSequenceKeypoint.new(0.55, C.VoidBlack),
	ColorSequenceKeypoint.new(1.0, C.AbyssPurple),
})

local BgLayer = Instance.new("Frame", rootContainer)
BgLayer.Name = "CinematicBackground"
BgLayer.Size = UDim2.fromScale(1, 1)
BgLayer.BackgroundTransparency = 1
BgLayer.ClipsDescendants = true
BgLayer.ZIndex = 11

for i, rCfg in ipairs({
	{ sz = 310, col = C.DarkViolet,    st = 2.4, trans = 0.65 },
	{ sz = 235, col = C.ArcaneViolet,  st = 1.8, trans = 0.55 },
	{ sz = 165, col = C.AncientGold,   st = 1.2, trans = 0.72 },
}) do
	local ring = Instance.new("Frame", BgLayer)
	ring.Name = "DimensionalRift_" .. i
	ring.Size = UDim2.fromOffset(rCfg.sz, rCfg.sz)
	ring.Position = UDim2.new(0.5, 0, 0.20, 0)
	ring.AnchorPoint = Vector2.new(0.5, 0.5)
	ring.BackgroundColor3 = rCfg.col
	ring.BackgroundTransparency = 0.94
	ring.BorderSizePixel = 0
	ring.ZIndex = 11
	makeCorner(ring, 999)
	local st = makeStroke(ring, rCfg.col, rCfg.st, rCfg.trans)
	table.insert(FXNodes.RiftRings, { obj = ring, stroke = st, baseSz = rCfg.sz, baseTrans = rCfg.trans })
end

for i = 1, 26 do
	local p = Instance.new("Frame", BgLayer)
	local isGold = (i % 4 == 0)
	p.Size = UDim2.fromOffset(isGold and 2 or 3, isGold and 10 or 7)
	p.BackgroundColor3 = isGold and C.AncientGold or ((i % 2 == 0) and C.PhantomPurple or C.SoulWhite)
	p.BackgroundTransparency = 0.45
	p.BorderSizePixel = 0
	p.ZIndex = 12
	makeCorner(p, 99)
	table.insert(FXNodes.SoulParticles, {
		obj = p,
		x = math.random(3, 97) / 100,
		spd = 0.08 + math.random(1, 10) / 120,
		off = math.random(),
		tier = (i <= 8) and "LOW" or ((i <= 17) and "MEDIUM" or "ULTRA"),
	})
end

-- ========================================================================= --
-- [SECTION 6 : DRAGGABLE TOP BAR (APOCALYPSE MODE, QUALITY, RESET, UNLOAD)]
-- ========================================================================= --
local TopBar = Instance.new("Frame", rootContainer)
TopBar.Name = "RealmTopBar"
TopBar.Size = UDim2.new(1, 0, 0, 42)
TopBar.BackgroundColor3 = C.Obsidian
TopBar.BackgroundTransparency = 0.12
TopBar.BorderSizePixel = 0
TopBar.Active = true
TopBar.ZIndex = 30

local topTitle = Instance.new("TextLabel", TopBar)
topTitle.Size = UDim2.new(0.48, 0, 1, 0)
topTitle.Position = UDim2.new(0, 14, 0, 0)
topTitle.BackgroundTransparency = 1
topTitle.Font = Enum.Font.GothamBold
topTitle.TextSize = 11
topTitle.TextColor3 = C.AncientGold
topTitle.TextXAlignment = Enum.TextXAlignment.Left
topTitle.ClipsDescendants = true
topTitle.Text = "VOID EMPEROR  |  " .. State.ModeLabel
topTitle.ZIndex = 31

local ctrlRow = Instance.new("Frame", TopBar)
ctrlRow.Size = UDim2.new(0.50, -10, 1, 0)
ctrlRow.Position = UDim2.new(0.50, 0, 0, 0)
ctrlRow.BackgroundTransparency = 1
ctrlRow.ZIndex = 31

local ctrlLay = Instance.new("UIListLayout", ctrlRow)
ctrlLay.FillDirection = Enum.FillDirection.Horizontal
ctrlLay.HorizontalAlignment = Enum.HorizontalAlignment.Right
ctrlLay.VerticalAlignment = Enum.VerticalAlignment.Center
ctrlLay.Padding = UDim.new(0, 5)

local function makeTopBtn(txt, w, col, onClick)
	local b = Instance.new("TextButton", ctrlRow)
	b.Size = UDim2.fromOffset(w, 24)
	b.BackgroundColor3 = C.VoidBlack
	b.AutoButtonColor = false
	b.Font = Enum.Font.GothamBold
	b.TextSize = 9
	b.TextColor3 = col or C.SoulWhite
	b.Text = txt
	b.ZIndex = 32
	makeCorner(b, 6)
	makeStroke(b, col or C.ArcaneViolet, 1, 0.4)
	b.MouseButton1Click:Connect(function() onClick(b) end)
	return b
end

local renderActiveTab

makeTopBtn("APOCALYPSE", 74, C.AncientGold, function()
	State.ApocalypseActive = true
	State.ApocalypseTimer = 3.2
end)

local qModes, qIdx = { "LOW", "MEDIUM", "ULTRA" }, 3
local function applyQuality()
	for _, sp in ipairs(FXNodes.SoulParticles) do
		if State.Quality == "LOW" then sp.obj.Visible = (sp.tier == "LOW")
		elseif State.Quality == "MEDIUM" then sp.obj.Visible = (sp.tier ~= "ULTRA")
		else sp.obj.Visible = true end
	end
end

makeTopBtn("ULTRA", 52, C.PhantomPurple, function(btn)
	qIdx = (qIdx % #qModes) + 1
	State.Quality = qModes[qIdx]
	btn.Text = State.Quality
	applyQuality()
end)

makeTopBtn("RESET", 46, C.SoulWhite, function()
	State.ActiveTab = "Overview"
	State.Quality = "ULTRA"
	for k in pairs(State.FX) do State.FX[k] = true end
	applyQuality()
	rootContainer.Position = UDim2.fromScale(0.5, 0.5)
	if renderActiveTab then renderActiveTab() end
end)

makeTopBtn("X", 26, Color3.fromRGB(255, 76, 96), function()
	for _, cn in ipairs(Conns) do pcall(function() cn:Disconnect() end) end
	table.clear(Conns)
	ScreenGui:Destroy()
end)

do
	local dragging, dragInput, startPos, origPos = false, nil, nil, nil
	TopBar.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			dragging = true; dragInput = inp; startPos = inp.Position; origPos = rootContainer.Position
			inp.Changed:Connect(function()
				if inp.UserInputState == Enum.UserInputState.End then dragging = false; dragInput = nil end
			end)
		end
	end)
	track(UserInputService.InputChanged:Connect(function(inp)
		if dragging and (inp == dragInput or inp.UserInputType == Enum.UserInputType.MouseMovement) then
			local d = inp.Position - startPos
			rootContainer.Position = UDim2.new(origPos.X.Scale, origPos.X.Offset + d.X, origPos.Y.Scale, origPos.Y.Offset + d.Y)
		end
	end))
end

-- ========================================================================= --
-- [SECTION 7 : MAIN SCROLLABLE PROFILE ARCHITECTURE]
-- ========================================================================= --
local Scroll = Instance.new("ScrollingFrame", rootContainer)
Scroll.Name = "VoidRealmScroll"
Scroll.Size = UDim2.new(1, 0, 1, -42)
Scroll.Position = UDim2.new(0, 0, 0, 42)
Scroll.BackgroundTransparency = 1
Scroll.BorderSizePixel = 0
Scroll.ScrollBarThickness = 3
Scroll.ScrollBarImageColor3 = C.AncientGold
Scroll.AutomaticCanvasSize = Enum.AutomaticSize.Y
Scroll.CanvasSize = UDim2.new(0, 0, 0, 0)
Scroll.ZIndex = 15

local scrollLay = Instance.new("UIListLayout", Scroll)
scrollLay.Padding = UDim.new(0, 12)
scrollLay.SortOrder = Enum.SortOrder.LayoutOrder
makePad(Scroll, 10, 14, 18, 14)

local Header = createRealmPanel(Scroll, {
	Name = "ArchitecturalProfileHeader",
	Order = 1,
	FixedHeight = true,
	Size = UDim2.new(1, 0, 0, 132),
	UseList = false,
	Pad = false,
	Z = 16,
})

local AvatarImg = Instance.new("ImageLabel", Header)
AvatarImg.Name = "UntouchedAvatarDP"
AvatarImg.Size = UDim2.fromOffset(76, 76)
AvatarImg.Position = UDim2.new(0, 18, 0.5, -38)
AvatarImg.BackgroundColor3 = C.Obsidian
AvatarImg.BorderSizePixel = 0
AvatarImg.ScaleType = Enum.ScaleType.Crop
AvatarImg.Image = "rbxthumb://type=AvatarHeadShot&id=" .. tostring(LocalPlayer.UserId) .. "&w=150&h=150"
AvatarImg.ZIndex = 18
makeCorner(AvatarImg, 999)

local NameBox = Instance.new("Frame", Header)
NameBox.Size = UDim2.new(1, -245, 1, -22)
NameBox.Position = UDim2.new(0, 110, 0, 11)
NameBox.BackgroundTransparency = 1
NameBox.ZIndex = 18

local DisplayLbl = Instance.new("TextLabel", NameBox)
DisplayLbl.Size = UDim2.new(1, 0, 0, 26); DisplayLbl.BackgroundTransparency = 1
DisplayLbl.Font = Enum.Font.GothamBold; DisplayLbl.TextSize = 20; DisplayLbl.TextColor3 = C.AncientGold
DisplayLbl.TextXAlignment = Enum.TextXAlignment.Left; DisplayLbl.ClipsDescendants = true; DisplayLbl.Text = LocalPlayer.DisplayName; DisplayLbl.ZIndex = 19
local dGrad = Instance.new("UIGradient", DisplayLbl)
dGrad.Rotation = 90; dGrad.Color = ColorSequence.new(C.SoulWhite, C.AncientGold)

local HandleLbl = Instance.new("TextLabel", NameBox)
HandleLbl.Size = UDim2.new(1, 0, 0, 16); HandleLbl.Position = UDim2.new(0, 0, 0, 28); HandleLbl.BackgroundTransparency = 1
HandleLbl.Font = Enum.Font.GothamMedium; HandleLbl.TextSize = 11; HandleLbl.TextColor3 = C.MutedSoul
HandleLbl.TextXAlignment = Enum.TextXAlignment.Left; HandleLbl.Text = "@" .. LocalPlayer.Name .. "  •  UID: " .. tostring(LocalPlayer.UserId); HandleLbl.ZIndex = 19

local TitleTag = Instance.new("TextLabel", NameBox)
TitleTag.Size = UDim2.fromOffset(162, 20); TitleTag.Position = UDim2.new(0, 0, 0, 50)
TitleTag.BackgroundColor3 = C.AbyssPurple; TitleTag.Font = Enum.Font.GothamBold; TitleTag.TextSize = 9
TitleTag.TextColor3 = C.AncientGold; TitleTag.Text = "❖  VOID EMPEROR REALM"; TitleTag.ZIndex = 19
makeCorner(TitleTag, 5); makeStroke(TitleTag, C.BurnishedGold, 1, 0.25)
table.insert(FXNodes.Inscriptions, TitleTag)

local SessionLbl = Instance.new("TextLabel", NameBox)
SessionLbl.Size = UDim2.new(1, 0, 0, 16); SessionLbl.Position = UDim2.new(0, 0, 0, 76); SessionLbl.BackgroundTransparency = 1
SessionLbl.Font = Enum.Font.GothamBold; SessionLbl.TextSize = 10; SessionLbl.TextColor3 = C.OnlineEmerald
SessionLbl.TextXAlignment = Enum.TextXAlignment.Left; SessionLbl.Text = "● ACTIVE SESSION  |  PREVIEW INTERFACE"; SessionLbl.ZIndex = 19

local HeaderBtns = Instance.new("Frame", Header)
HeaderBtns.Size = UDim2.new(0, 120, 0, 72); HeaderBtns.Position = UDim2.new(1, -134, 0.5, -36); HeaderBtns.BackgroundTransparency = 1; HeaderBtns.ZIndex = 19
local hbLay = Instance.new("UIListLayout", HeaderBtns); hbLay.Padding = UDim.new(0, 8); hbLay.VerticalAlignment = Enum.VerticalAlignment.Center

createRealmButton(HeaderBtns, {
	Size = UDim2.new(1, 0, 0, 30), Variant = "primary", Text = "APOCALYPSE FX", TextSize = 10,
	OnClick = function() State.ApocalypseActive = true; State.ApocalypseTimer = 3.2 end,
})
createRealmButton(HeaderBtns, {
	Size = UDim2.new(1, 0, 0, 30), Variant = "secondary", Text = "COPY USER ID", TextSize = 10,
	OnClick = function(b)
		if type(setclipboard) == "function" then pcall(setclipboard, tostring(LocalPlayer.UserId)) end
		b.Text = "COPIED!"
		task.delay(1.4, function() if b and b.Parent then b.Text = "COPY USER ID" end end)
	end,
})

local TabNames = { "Overview", "Archive", "Stats", "Friends", "Achievements", "Timeline", "Settings" }

local TabBar = Instance.new("ScrollingFrame", Scroll)
TabBar.Name = "DimensionalNavTabs"; TabBar.Size = UDim2.new(1, 0, 0, 38)
TabBar.BackgroundColor3 = C.VoidBlack; TabBar.BackgroundTransparency = 0.1; TabBar.BorderSizePixel = 0
TabBar.ScrollBarThickness = 0; TabBar.ScrollingDirection = Enum.ScrollingDirection.X
TabBar.AutomaticCanvasSize = Enum.AutomaticSize.X; TabBar.CanvasSize = UDim2.new(0, 0, 0, 0)
TabBar.LayoutOrder = 2; TabBar.ZIndex = 16
makeCorner(TabBar, 9); makeStroke(TabBar, C.DarkViolet, 1.1, 0.3); makePad(TabBar, 4, 6, 4, 6)

local tbLay = Instance.new("UIListLayout", TabBar)
tbLay.FillDirection = Enum.FillDirection.Horizontal; tbLay.Padding = UDim.new(0, 6); tbLay.VerticalAlignment = Enum.VerticalAlignment.Center

local TabMap = {}

local ContentHost = Instance.new("Frame", Scroll)
ContentHost.Name = "TabContentHost"; ContentHost.Size = UDim2.new(1, 0, 0, 0)
ContentHost.AutomaticSize = Enum.AutomaticSize.Y; ContentHost.BackgroundTransparency = 1
ContentHost.LayoutOrder = 3; ContentHost.ZIndex = 16
local chLay = Instance.new("UIListLayout", ContentHost)
chLay.Padding = UDim.new(0, 10); chLay.SortOrder = Enum.SortOrder.LayoutOrder

-- ========================================================================= --
-- [SECTION 8 : SECTION BUILDERS (ARCHIVE, STATS, FRIENDS, ACHIEVEMENTS, ETC.)]
-- ========================================================================= --
local function buildArchiveAbout(parent, order)
	local p = createRealmPanel(parent, { Name = "AncientArchivePanel", Order = order, Z = 17 })
	local h = Instance.new("TextLabel", p)
	h.Size = UDim2.new(1, 0, 0, 20); h.BackgroundTransparency = 1; h.Font = Enum.Font.GothamBold; h.TextSize = 13
	h.TextColor3 = C.AncientGold; h.TextXAlignment = Enum.TextXAlignment.Left; h.Text = "◈  ANCIENT ARCHIVE — ABOUT"; h.LayoutOrder = 1; h.ZIndex = 18
	addOrnamentalSeparator(p, 2, 18)

	local body = Instance.new("TextLabel", p)
	body.Size = UDim2.new(1, 0, 0, 0); body.AutomaticSize = Enum.AutomaticSize.Y; body.BackgroundTransparency = 1
	body.Font = Enum.Font.Gotham; body.TextSize = 11; body.TextColor3 = C.SoulWhite; body.TextWrapped = true; body.TextXAlignment = Enum.TextXAlignment.Left
	body.LayoutOrder = 3; body.ZIndex = 18
	body.Text = "Void Emperor — Apocalyptic God Realm interface preview. Designed with gothic obsidian architecture, illuminated golden circuitry, and dimensional rift lighting. Your Roblox avatar and native UI remain completely untouched."

	local meta = Instance.new("TextLabel", p)
	meta.Size = UDim2.new(1, 0, 0, 16); meta.BackgroundTransparency = 1; meta.Font = Enum.Font.GothamMedium; meta.TextSize = 10
	meta.TextColor3 = C.MutedSoul; meta.TextXAlignment = Enum.TextXAlignment.Left; meta.LayoutOrder = 4; meta.ZIndex = 18
	meta.Text = "Account Age: " .. tostring(LocalPlayer.AccountAge) .. " Days  •  PlaceId: " .. tostring(game.PlaceId)
end

local function buildStats(parent, order)
	local p = createRealmPanel(parent, { Name = "StatisticsRealmPanel", Order = order, Z = 17 })
	local h = Instance.new("TextLabel", p)
	h.Size = UDim2.new(1, 0, 0, 20); h.BackgroundTransparency = 1; h.Font = Enum.Font.GothamBold; h.TextSize = 13
	h.TextColor3 = C.AncientGold; h.TextXAlignment = Enum.TextXAlignment.Left; h.Text = "❖  REALM STATISTICS (PREVIEW / SAMPLE)"; h.LayoutOrder = 1; h.ZIndex = 18
	addOrnamentalSeparator(p, 2, 18)

	local gw = Instance.new("Frame", p)
	gw.Size = UDim2.new(1, 0, 0, 0); gw.AutomaticSize = Enum.AutomaticSize.Y; gw.BackgroundTransparency = 1; gw.LayoutOrder = 3; gw.ZIndex = 18
	local g = Instance.new("UIGridLayout", gw)
	g.CellSize = UDim2.new(0.32, -4, 0, 70); g.CellPadding = UDim.new(0, 8, 0, 8); g.HorizontalAlignment = Enum.HorizontalAlignment.Center

	local items = {
		{ ic = "✦", title = "SERVER PLAYERS", val = tostring(#Players:GetPlayers()), accent = C.ArcaneViolet },
		{ ic = "◈", title = "ACCOUNT AGE",    val = tostring(LocalPlayer.AccountAge) .. "d", accent = C.AncientGold },
		{ ic = "❖", title = "FOLLOWERS",      val = "Sample: 2.1K", accent = C.PhantomPurple },
		{ ic = "◉", title = "REALM VIEWS",    val = "Sample: 14K",  accent = C.BurnishedGold },
		{ ic = "⚡", title = "STATUS",         val = "Live Session", accent = C.OnlineEmerald },
		{ ic = "♛", title = "MILESTONES",     val = "Sample: 18",   accent = C.AncientGold },
	}

	for i, it in ipairs(items) do
		local c = Instance.new("Frame", gw)
		c.BackgroundColor3 = C.Obsidian; c.BorderSizePixel = 0; c.LayoutOrder = i; c.ZIndex = 19
		makeCorner(c, 8)
		local st = makeStroke(c, it.accent, 1.1, 0.35)

		local bar = Instance.new("Frame", c)
		bar.Size = UDim2.new(0.5, 0, 0, 2); bar.Position = UDim2.new(0.25, 0, 0, 0); bar.BackgroundColor3 = it.accent; bar.BorderSizePixel = 0; bar.ZIndex = 20

		local ic = Instance.new("TextLabel", c)
		ic.Size = UDim2.fromOffset(20, 20); ic.Position = UDim2.new(0, 8, 0, 8); ic.BackgroundTransparency = 1
		ic.Font = Enum.Font.GothamBold; ic.TextSize = 13; ic.TextColor3 = it.accent; ic.Text = it.ic; ic.ZIndex = 20

		local vl = Instance.new("TextLabel", c)
		vl.Size = UDim2.new(1, -16, 0, 20); vl.Position = UDim2.new(0, 8, 0, 29); vl.BackgroundTransparency = 1
		vl.Font = Enum.Font.GothamBold; vl.TextSize = 12; vl.TextColor3 = C.AncientGold; vl.TextXAlignment = Enum.TextXAlignment.Left; vl.Text = it.val; vl.ZIndex = 20

		local tl = Instance.new("TextLabel", c)
		tl.Size = UDim2.new(1, -16, 0, 14); tl.Position = UDim2.new(0, 8, 0, 50); tl.BackgroundTransparency = 1
		tl.Font = Enum.Font.GothamMedium; tl.TextSize = 9; tl.TextColor3 = C.MutedSoul; tl.TextXAlignment = Enum.TextXAlignment.Left; tl.Text = it.title; tl.ZIndex = 20

		c.MouseEnter:Connect(function() TweenService:Create(st, T.Fast, { Color = C.AncientGold, Transparency = 0 }):Play() end)
		c.MouseLeave:Connect(function() TweenService:Create(st, T.Fast, { Color = it.accent, Transparency = 0.35 }):Play() end)
	end
end

local function buildFriends(parent, order)
	local p = createRealmPanel(parent, { Name = "FriendsRealmPanel", Order = order, Z = 17 })
	local h = Instance.new("TextLabel", p)
	h.Size = UDim2.new(1, 0, 0, 20); h.BackgroundTransparency = 1; h.Font = Enum.Font.GothamBold; h.TextSize = 13
	h.TextColor3 = C.AncientGold; h.TextXAlignment = Enum.TextXAlignment.Left; h.Text = "✦  ACTIVE SERVER ROSTER"; h.LayoutOrder = 1; h.ZIndex = 18
	addOrnamentalSeparator(p, 2, 18)

	local gw = Instance.new("Frame", p)
	gw.Size = UDim2.new(1, 0, 0, 0); gw.AutomaticSize = Enum.AutomaticSize.Y; gw.BackgroundTransparency = 1; gw.LayoutOrder = 3; gw.ZIndex = 18
	local g = Instance.new("UIGridLayout", gw)
	g.CellSize = UDim2.new(0.485, 0, 0, 52); g.CellPadding = UDim.new(0, 8, 0, 8)

	local shown = 0
	for _, plr in ipairs(Players:GetPlayers()) do
		if plr ~= LocalPlayer and shown < 6 then
			shown = shown + 1
			local fc = Instance.new("Frame", gw)
			fc.BackgroundColor3 = C.Obsidian; fc.BorderSizePixel = 0; fc.ZIndex = 19
			makeCorner(fc, 8)
			local st = makeStroke(fc, C.DarkViolet, 1, 0.35)

			local av = Instance.new("ImageLabel", fc)
			av.Size = UDim2.fromOffset(34, 34); av.Position = UDim2.new(0, 8, 0.5, -17); av.BackgroundColor3 = C.VoidBlack
			av.ScaleType = Enum.ScaleType.Crop; av.Image = "rbxthumb://type=AvatarHeadShot&id=" .. tostring(plr.UserId) .. "&w=150&h=150"; av.ZIndex = 20
			makeCorner(av, 999)

			local nm = Instance.new("TextLabel", fc)
			nm.Size = UDim2.new(1, -60, 0, 18); nm.Position = UDim2.new(0, 48, 0, 8); nm.BackgroundTransparency = 1
			nm.Font = Enum.Font.GothamBold; nm.TextSize = 11; nm.TextColor3 = C.SoulWhite; nm.TextXAlignment = Enum.TextXAlignment.Left; nm.ClipsDescendants = true; nm.Text = plr.DisplayName; nm.ZIndex = 20

			local un = Instance.new("TextLabel", fc)
			un.Size = UDim2.new(1, -60, 0, 14); un.Position = UDim2.new(0, 48, 0, 26); un.BackgroundTransparency = 1
			un.Font = Enum.Font.Gotham; un.TextSize = 9; un.TextColor3 = C.BurnishedGold; un.TextXAlignment = Enum.TextXAlignment.Left; un.ClipsDescendants = true; un.Text = "@" .. plr.Name; un.ZIndex = 20

			fc.MouseEnter:Connect(function() TweenService:Create(st, T.Fast, { Color = C.AncientGold, Transparency = 0.05 }):Play() end)
			fc.MouseLeave:Connect(function() TweenService:Create(st, T.Fast, { Color = C.DarkViolet, Transparency = 0.35 }):Play() end)
		end
	end

	if shown == 0 then
		local em = Instance.new("TextLabel", p)
		em.Size = UDim2.new(1, 0, 0, 22); em.BackgroundTransparency = 1; em.Font = Enum.Font.Gotham; em.TextSize = 11
		em.TextColor3 = C.MutedSoul; em.Text = "No other players in this server instance."; em.LayoutOrder = 4; em.ZIndex = 18
	end
end

local function buildAchievements(parent, order)
	local p = createRealmPanel(parent, { Name = "DivineAchievementsPanel", Order = order, Z = 17 })
	local h = Instance.new("TextLabel", p)
	h.Size = UDim2.new(1, 0, 0, 20); h.BackgroundTransparency = 1; h.Font = Enum.Font.GothamBold; h.TextSize = 13
	h.TextColor3 = C.AncientGold; h.TextXAlignment = Enum.TextXAlignment.Left; h.Text = "♛  DIVINE ACHIEVEMENTS (SAMPLE SLOTS)"; h.LayoutOrder = 1; h.ZIndex = 18
	addOrnamentalSeparator(p, 2, 18)

	local slots = {
		{ title = "Architect of the Void", rarity = "MYTHIC SAMPLE",    desc = "Preview slot demonstrating mythic gold-violet framing.", mythic = true },
		{ title = "Rift Sovereign",        rarity = "LEGENDARY SAMPLE", desc = "Placeholder milestone — does not fabricate real Roblox badges.", mythic = true },
		{ title = "Obsidian Sentinel",     rarity = "EPIC SAMPLE",      desc = "Standard dark metallic achievement presentation.", mythic = false },
	}

	for idx, a in ipairs(slots) do
		local row = Instance.new("Frame", p)
		row.Size = UDim2.new(1, 0, 0, 54); row.BackgroundColor3 = C.Obsidian; row.BorderSizePixel = 0; row.LayoutOrder = idx + 2; row.ZIndex = 18
		makeCorner(row, 8)
		makeStroke(row, a.mythic and C.AncientGold or C.ArcaneViolet, a.mythic and 1.3 or 1.0, a.mythic and 0.15 or 0.4)

		local ic = Instance.new("TextLabel", row)
		ic.Size = UDim2.fromOffset(34, 34); ic.Position = UDim2.new(0, 10, 0.5, -17); ic.BackgroundColor3 = C.AbyssPurple
		ic.Font = Enum.Font.GothamBold; ic.TextSize = 15; ic.TextColor3 = a.mythic and C.AncientGold or C.PhantomPurple; ic.Text = a.mythic and "✦" or "◈"; ic.ZIndex = 19
		makeCorner(ic, 7); makeStroke(ic, C.BurnishedGold, 1, 0.3)

		local t = Instance.new("TextLabel", row)
		t.Size = UDim2.new(1, -160, 0, 18); t.Position = UDim2.new(0, 54, 0, 8); t.BackgroundTransparency = 1
		t.Font = Enum.Font.GothamBold; t.TextSize = 11; t.TextColor3 = C.AncientGold; t.TextXAlignment = Enum.TextXAlignment.Left; t.Text = a.title; t.ZIndex = 19

		local d = Instance.new("TextLabel", row)
		d.Size = UDim2.new(1, -64, 0, 16); d.Position = UDim2.new(0, 54, 0, 28); d.BackgroundTransparency = 1
		d.Font = Enum.Font.Gotham; d.TextSize = 9; d.TextColor3 = C.MutedSoul; d.TextXAlignment = Enum.TextXAlignment.Left; d.ClipsDescendants = true; d.Text = a.desc; d.ZIndex = 19

		local r = Instance.new("TextLabel", row)
		r.Size = UDim2.fromOffset(102, 18); r.Position = UDim2.new(1, -110, 0, 8); r.BackgroundColor3 = C.VoidBlack
		r.Font = Enum.Font.GothamBold; r.TextSize = 8; r.TextColor3 = a.mythic and C.AncientGold or C.PhantomPurple; r.Text = a.rarity; r.ZIndex = 19
		makeCorner(r, 5); makeStroke(r, a.mythic and C.AncientGold or C.ArcaneViolet, 1, 0.35)
	end
end

local function buildTimeline(parent, order)
	local p = createRealmPanel(parent, { Name = "ActivityTimelinePanel", Order = order, Z = 17 })
	local h = Instance.new("TextLabel", p)
	h.Size = UDim2.new(1, 0, 0, 20); h.BackgroundTransparency = 1; h.Font = Enum.Font.GothamBold; h.TextSize = 13
	h.TextColor3 = C.AncientGold; h.TextXAlignment = Enum.TextXAlignment.Left; h.Text = "⚡  ACTIVITY TIMELINE"; h.LayoutOrder = 1; h.ZIndex = 18
	addOrnamentalSeparator(p, 2, 18)

	local events = {
		"• Session initialized in PlaceId " .. tostring(game.PlaceId),
		"• Void Emperor theme preview mounted safely",
		"• Graphics profile active: " .. State.Quality,
	}
	for i, txt in ipairs(events) do
		local lbl = Instance.new("TextLabel", p)
		lbl.Size = UDim2.new(1, 0, 0, 18); lbl.BackgroundTransparency = 1; lbl.Font = Enum.Font.Gotham; lbl.TextSize = 11
		lbl.TextColor3 = C.SoulWhite; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.Text = txt; lbl.LayoutOrder = i + 2; lbl.ZIndex = 18
	end
end

local function buildSettings(parent, order)
	local p = createRealmPanel(parent, { Name = "EffectsControllerPanel", Order = order, Z = 17 })
	local h = Instance.new("TextLabel", p)
	h.Size = UDim2.new(1, 0, 0, 20); h.BackgroundTransparency = 1; h.Font = Enum.Font.GothamBold; h.TextSize = 13
	h.TextColor3 = C.AncientGold; h.TextXAlignment = Enum.TextXAlignment.Left; h.Text = "⚙  ANIMATION & EFFECTS CONTROLLER"; h.LayoutOrder = 1; h.ZIndex = 18
	addOrnamentalSeparator(p, 2, 18)

	local toggles = {
		{ key = "SoulRain",        label = "Soul Rain Particles" },
		{ key = "GoldenCircuit",   label = "Golden Circuit Pulses" },
		{ key = "RiftDistortion",  label = "Dimensional Rift Distortion" },
		{ key = "InscriptionGlow", label = "Ancient Inscription Glow" },
		{ key = "EmperorEntrance", label = "Emperor Entrance Transitions" },
	}

	for idx, tg in ipairs(toggles) do
		createRealmButton(p, {
			Size = UDim2.new(1, 0, 0, 30),
			Variant = State.FX[tg.key] and "primary" or "secondary",
			Text = tg.label .. ": " .. (State.FX[tg.key] and "ON" or "OFF"),
			TextSize = 10,
			Order = idx + 2,
			OnClick = function(b)
				State.FX[tg.key] = not State.FX[tg.key]
				b.Text = tg.label .. ": " .. (State.FX[tg.key] and "ON" or "OFF")
				renderActiveTab()
			end,
		})
	end
end

-- ========================================================================= --
-- [SECTION 9 : TAB ROUTING]
-- ========================================================================= --
renderActiveTab = function()
	for _, ch in ipairs(ContentHost:GetChildren()) do
		if not ch:IsA("UIListLayout") then ch:Destroy() end
	end

	for name, data in pairs(TabMap) do
		local act = (name == State.ActiveTab)
		TweenService:Create(data.btn, T.Fast, {
			BackgroundColor3 = act and C.AbyssPurple or C.Obsidian,
			TextColor3 = act and C.SoulWhite or C.AncientGold,
		}):Play()
		data.line.Visible = act
	end

	if State.ActiveTab == "Overview" then
		buildArchiveAbout(ContentHost, 1)
		buildStats(ContentHost, 2)
		buildFriends(ContentHost, 3)
		buildAchievements(ContentHost, 4)
	elseif State.ActiveTab == "Archive" then
		buildArchiveAbout(ContentHost, 1)
	elseif State.ActiveTab == "Stats" then
		buildStats(ContentHost, 1)
	elseif State.ActiveTab == "Friends" then
		buildFriends(ContentHost, 1)
	elseif State.ActiveTab == "Achievements" then
		buildAchievements(ContentHost, 1)
	elseif State.ActiveTab == "Timeline" then
		buildTimeline(ContentHost, 1)
	elseif State.ActiveTab == "Settings" then
		buildSettings(ContentHost, 1)
	end

	playEmperorEntrance(ContentHost)
end

for idx, name in ipairs(TabNames) do
	local tb = Instance.new("TextButton", TabBar)
	tb.Size = UDim2.fromOffset(88, 28); tb.BackgroundColor3 = C.Obsidian; tb.AutoButtonColor = false
	tb.Font = Enum.Font.GothamBold; tb.TextSize = 10; tb.TextColor3 = C.AncientGold; tb.Text = name; tb.LayoutOrder = idx; tb.ZIndex = 17
	makeCorner(tb, 6)

	local ul = Instance.new("Frame", tb)
	ul.Size = UDim2.new(0.8, 0, 0, 2); ul.Position = UDim2.new(0.1, 0, 1, -2); ul.BackgroundColor3 = C.AncientGold; ul.BorderSizePixel = 0; ul.Visible = false; ul.ZIndex = 18
	Instance.new("UIGradient", ul).Color = ColorSequence.new(C.AncientGold, C.ArcaneViolet)

	TabMap[name] = { btn = tb, line = ul }
	tb.MouseButton1Click:Connect(function()
		State.ActiveTab = name
		renderActiveTab()
	end)
end

renderActiveTab()

-- ========================================================================= --
-- [SECTION 10 : RESPONSIVE SCALING & ANIMATION LOOP]
-- ========================================================================= --
local cam = workspace.CurrentCamera
if cam then
	track(cam:GetPropertyChangedSignal("ViewportSize"):Connect(function()
		local w, h = computeBounds()
		rootContainer.Size = UDim2.fromOffset(w, h)
	end))
end

local t = 0
track(RunService.RenderStepped:Connect(function(dt)
	if not ScreenGui.Parent then return end
	dt = math.min(dt, 0.05)
	t = t + dt

	local mult = 1.0
	if State.ApocalypseActive then
		State.ApocalypseTimer = State.ApocalypseTimer - dt
		mult = 3.5
		if State.ApocalypseTimer <= 0 then
			State.ApocalypseActive = false
		end
	end

	for _, b in ipairs(FXNodes.BorderGradients) do
		if b.grad and b.grad.Parent then
			b.grad.Rotation = (t * b.speed * mult) % 360
		end
	end

	for i, r in ipairs(FXNodes.RiftRings) do
		r.obj.Visible = State.FX.RiftDistortion
		if State.FX.RiftDistortion then
			local w = (math.sin(t * 1.6 * mult + i) + 1) * 0.5
			local sz = r.baseSz + w * (State.ApocalypseActive and 34 or 12)
			r.obj.Size = UDim2.fromOffset(sz, sz)
			r.stroke.Transparency = math.clamp(r.baseTrans - w * (State.ApocalypseActive and 0.35 or 0.15), 0.12, 0.92)
		end
	end

	for _, sp in ipairs(FXNodes.SoulParticles) do
		if State.FX.SoulRain and sp.obj.Visible then
			local prog = (t * sp.spd * mult + sp.off) % 1
			sp.obj.Position = UDim2.new(sp.x, 0, -0.05 + prog * 1.1, 0)
			sp.obj.BackgroundTransparency = 1 - (math.sin(prog * math.pi) * 0.75)
		else
			sp.obj.BackgroundTransparency = 1
		end
	end

	for _, cl in ipairs(FXNodes.CircuitLines) do
		if cl.track and cl.track.Parent then
			cl.track.Visible = State.FX.GoldenCircuit
			if State.FX.GoldenCircuit then
				local prog = (t * 0.45 * mult + cl.phase) % 1
				cl.pulse.Position = UDim2.new(-0.3 + prog * 1.6, 0, 0, 0)
			end
		end
	end

	if State.FX.InscriptionGlow then
		local glow = (math.sin(t * 2.4 * mult) + 1) * 0.5
		local col = C.BurnishedGold:Lerp(C.AncientGold, glow)
		for _, lbl in ipairs(FXNodes.Inscriptions) do
			if lbl and lbl.Parent then
				lbl.TextColor3 = State.ApocalypseActive and C.SoulWhite or col
			end
		end
	end
end))

ScreenGui.Destroying:Connect(function()
	for _, cn in ipairs(Conns) do pcall(function() cn:Disconnect() end) end
	table.clear(Conns)
end)

print("[VOID EMPEROR — APOCALYPTIC GOD REALM] Profile Interface Loaded.")
