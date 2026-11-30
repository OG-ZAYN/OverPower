-- ========================================================================= --
--  OBSIDIAN ECLIPSE — INFINITY GOD TIER PROFILE THEME
--  COMPATIBLE: DELTA EXECUTOR | PC | MOBILE | TABLET | UNIVERSAL EXECUTORS
--  SCOPE: Profile Page Visual Theme & Preview UI ONLY (Avatar 100% Untouched)
-- ========================================================================= --

local Players = game:GetService("Players")
local TweenService = game:GetService("TweenService")
local RunService = game:GetService("RunService")
local UserInputService = game:GetService("UserInputService")

local LocalPlayer = Players.LocalPlayer
if not LocalPlayer then return end

-- ========================================================================= --
-- [SECTION 1 : SAFE GUI ROOT & CLEANUP REGISTRY]
-- ========================================================================= --
local function getGuiRoot()
	if type(gethui) == "function" then
		local ok, hui = pcall(gethui)
		if ok and hui then return hui end
	end
	local okCG, cg = pcall(function() return game:GetService("CoreGui") end)
	if okCG and cg then return cg end
	return LocalPlayer:WaitForChild("PlayerGui")
end

local GUI_ROOT = getGuiRoot()
local GUI_NAME = "ObsidianEclipse_InfinityGodTier_Profile"

-- Remove only previous instance created by this script
local prior = GUI_ROOT:FindFirstChild(GUI_NAME)
if prior then prior:Destroy() end

local Connections = {}
local function trackConn(conn)
	if conn then table.insert(Connections, conn) end
	return conn
end

-- ========================================================================= --
-- [SECTION 2 : DESIGN IDENTITY & COLOR PALETTE]
-- ========================================================================= --
local PALETTE = {
	ObsidianBlack  = Color3.fromRGB(8, 8, 16),     -- #080810
	MidnightPurple = Color3.fromRGB(24, 11, 46),   -- #180B2E
	RoyalViolet    = Color3.fromRGB(101, 0, 184),  -- #6500B8
	ElectricPurple = Color3.fromRGB(160, 32, 240), -- #A020F0
	MoltenGold     = Color3.fromRGB(255, 208, 68), -- #FFD044
	ChampagneGold  = Color3.fromRGB(232, 199, 122),-- #E8C77A
	IceWhite       = Color3.fromRGB(244, 240, 255),-- #F4F0FF
	DarkGlass      = Color3.fromRGB(14, 10, 26),
	MetallicCard   = Color3.fromRGB(18, 13, 34),
	MetallicHover  = Color3.fromRGB(28, 18, 52),
	MutedText      = Color3.fromRGB(162, 152, 196),
	OnlineGreen    = Color3.fromRGB(24, 224, 148),
	RareGlow       = Color3.fromRGB(255, 184, 42),
}

local TWEEN = {
	Fast   = TweenInfo.new(0.16, Enum.EasingStyle.Quad, Enum.EasingDirection.Out),
	Smooth = TweenInfo.new(0.28, Enum.EasingStyle.Quint, Enum.EasingDirection.Out),
	Slow   = TweenInfo.new(0.55, Enum.EasingStyle.Sine, Enum.EasingDirection.InOut),
}

-- ========================================================================= --
-- [SECTION 3 : STATE & CONFIGURATION]
-- ========================================================================= --
local State = {
	EffectsEnabled = true,
	Quality = "ULTRA", -- "LOW" | "MEDIUM" | "ULTRA"
	ActiveTab = "Overview",
	CinematicActive = false,
	CinematicTimer = 0,
	ModeSource = "Standalone Preview (Sample Data)",
}

-- Registry for animated effects
local FX = {
	Particles = {},
	Rays = {},
	RoyalBorders = {},
	Sweeps = {},
	EclipseRings = {},
	PhantomEdges = {},
}

-- ========================================================================= --
-- [SECTION 4 : ORIGINAL GAME PROFILE COMPATIBILITY DETECTION]
-- ========================================================================= --
local function detectAccessibleProfileUI()
	local pg = LocalPlayer:FindFirstChildOfClass("PlayerGui")
	if not pg then return nil end
	for _, gui in ipairs(pg:GetChildren()) do
		if gui:IsA("ScreenGui") and gui.Name ~= GUI_NAME then
			local low = gui.Name:lower()
			if low:find("profile") and gui:FindFirstChildOfClass("Frame") then
				return gui
			end
		end
	end
	return nil
end

local detectedGameProfile = detectAccessibleProfileUI()
if detectedGameProfile then
	State.ModeSource = "Preview Overlay (Detected: " .. detectedGameProfile.Name .. ")"
end

-- ========================================================================= --
-- [SECTION 5 : REUSABLE UI & MICRO-DETAIL BUILDERS]
-- ========================================================================= --
local function addCorner(parent, px)
	local c = Instance.new("UICorner")
	c.CornerRadius = UDim.new(0, px or 10)
	c.Parent = parent
	return c
end

local function addStroke(parent, color, thickness, trans)
	local s = Instance.new("UIStroke")
	s.Color = color or PALETTE.RoyalViolet
	s.Thickness = thickness or 1.2
	s.Transparency = trans or 0.25
	s.ApplyStrokeMode = Enum.ApplyStrokeMode.Border
	s.Parent = parent
	return s
end

local function addPadding(parent, t, r, b, l)
	local p = Instance.new("UIPadding")
	p.PaddingTop = UDim.new(0, t or 10)
	p.PaddingRight = UDim.new(0, r or t or 10)
	p.PaddingBottom = UDim.new(0, b or t or 10)
	p.PaddingLeft = UDim.new(0, l or r or t or 10)
	p.Parent = parent
	return p
end

-- Angular corner brackets for luxury royal panels
local function addCornerBrackets(parent, color, sizePx, z)
	local sz = sizePx or 10
	local col = color or PALETTE.MoltenGold
	local zIdx = z or (parent.ZIndex + 3)

	local corners = {
		{ x = 0, y = 0, ax = 0, ay = 0, ox = 3, oy = 3 },
		{ x = 1, y = 0, ax = 1, ay = 0, ox = -3, oy = 3 },
		{ x = 0, y = 1, ax = 0, ay = 1, ox = 3, oy = -3 },
		{ x = 1, y = 1, ax = 1, ay = 1, ox = -3, oy = -3 },
	}
	for _, c in ipairs(corners) do
		local h = Instance.new("Frame", parent)
		h.Size = UDim2.new(0, sz, 0, 2)
		h.Position = UDim2.new(c.x, c.ox, c.y, c.oy)
		h.AnchorPoint = Vector2.new(c.ax, c.ay)
		h.BackgroundColor3 = col
		h.BackgroundTransparency = 0.2
		h.BorderSizePixel = 0
		h.ZIndex = zIdx

		local v = Instance.new("Frame", parent)
		v.Size = UDim2.new(0, 2, 0, sz)
		v.Position = UDim2.new(c.x, c.ox, c.y, c.oy)
		v.AnchorPoint = Vector2.new(c.ax, c.ay)
		v.BackgroundColor3 = col
		v.BackgroundTransparency = 0.2
		v.BorderSizePixel = 0
		v.ZIndex = zIdx
	end
end

-- Fine metallic separator line
local function addSeparator(parent, order, z)
	local sep = Instance.new("Frame", parent)
	sep.Name = "MetallicSeparator"
	sep.Size = UDim2.new(1, 0, 0, 1)
	sep.BackgroundColor3 = Color3.fromRGB(255, 255, 255)
	sep.BackgroundTransparency = 0.25
	sep.BorderSizePixel = 0
	sep.LayoutOrder = order or 0
	sep.ZIndex = z or (parent.ZIndex + 1)

	local g = Instance.new("UIGradient", sep)
	g.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.0, PALETTE.ObsidianBlack),
		ColorSequenceKeypoint.new(0.25, PALETTE.RoyalViolet),
		ColorSequenceKeypoint.new(0.5, PALETTE.MoltenGold),
		ColorSequenceKeypoint.new(0.75, PALETTE.RoyalViolet),
		ColorSequenceKeypoint.new(1.0, PALETTE.ObsidianBlack),
	})
	return sep
end

-- Attach animated golden light sweep to any panel
local function attachGoldenSweep(parent, z)
	local holder = Instance.new("Frame", parent)
	holder.Name = "GoldenSweepLayer"
	holder.Size = UDim2.fromScale(1, 1)
	holder.BackgroundTransparency = 1
	holder.ClipsDescendants = true
	holder.ZIndex = z or (parent.ZIndex + 1)

	local beam = Instance.new("Frame", holder)
	beam.Size = UDim2.new(0.22, 0, 2.2, 0)
	beam.Position = UDim2.new(-0.35, 0, -0.6, 0)
	beam.Rotation = 22
	beam.BackgroundColor3 = PALETTE.MoltenGold
	beam.BackgroundTransparency = 0.88
	beam.BorderSizePixel = 0
	beam.ZIndex = holder.ZIndex

	local g = Instance.new("UIGradient", beam)
	g.Color = ColorSequence.new(PALETTE.ChampagneGold, PALETTE.MoltenGold)
	g.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0.0, 1),
		NumberSequenceKeypoint.new(0.5, 0.72),
		NumberSequenceKeypoint.new(1.0, 1),
	})

	table.insert(FX.Sweeps, { beam = beam, holder = holder, phase = math.random() * 6 })
	return holder
end

-- Reusable luxury panel with royal border & corner brackets
local function createLuxuryPanel(parent, props)
	local card = Instance.new("Frame", parent)
	card.Name = props.Name or "ObsidianPanel"
	card.Size = props.Size or UDim2.new(1, 0, 0, 0)
	if not props.FixedHeight then
		card.AutomaticSize = Enum.AutomaticSize.Y
	end
	card.BackgroundColor3 = props.Background or PALETTE.DarkGlass
	card.BackgroundTransparency = props.Transparency or 0.08
	card.BorderSizePixel = 0
	card.ClipsDescendants = true
	card.LayoutOrder = props.LayoutOrder or 0
	card.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 1)
	addCorner(card, props.Radius or 10)

	local g = Instance.new("UIGradient", card)
	g.Rotation = 135
	g.Color = ColorSequence.new(props.GradA or PALETTE.ObsidianBlack, props.GradB or PALETTE.MidnightPurple)

	local st = addStroke(card, Color3.fromRGB(255, 255, 255), props.StrokeThick or 1.3, 0.18)
	local stGrad = Instance.new("UIGradient", st)
	stGrad.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.0, PALETTE.RoyalViolet),
		ColorSequenceKeypoint.new(0.5, PALETTE.MoltenGold),
		ColorSequenceKeypoint.new(1.0, PALETTE.ElectricPurple),
	})
	if props.RoyalBorder ~= false then
		table.insert(FX.RoyalBorders, { grad = stGrad, stroke = st, speed = props.BorderSpeed or 32 })
	end

	if props.Brackets ~= false then
		addCornerBrackets(card, PALETTE.MoltenGold, 8, card.ZIndex + 3)
	end
	if props.Sweep then
		attachGoldenSweep(card, card.ZIndex + 1)
	end
	if props.Padding ~= false then
		addPadding(card, props.PadY or 12, props.PadX or 14, props.PadY or 12, props.PadX or 14)
	end
	if props.UseList ~= false then
		local lay = Instance.new("UIListLayout", card)
		lay.Padding = UDim.new(0, props.ListGap or 8)
		lay.SortOrder = Enum.SortOrder.LayoutOrder
	end

	return card
end

-- Reusable Primary (Metallic Gold) & Secondary (Obsidian + Gold Border) buttons
local function createPremiumButton(parent, props)
	local isPrimary = (props.Variant == "primary")
	local btn = Instance.new("TextButton", parent)
	btn.Name = props.Name or "PremiumButton"
	btn.Size = props.Size or UDim2.new(0, 120, 0, 32)
	btn.Position = props.Position or UDim2.new(0, 0, 0, 0)
	btn.AutoButtonColor = false
	btn.BorderSizePixel = 0
	btn.ClipsDescendants = true
	btn.Font = Enum.Font.GothamBold
	btn.TextSize = props.TextSize or 11
	btn.Text = tostring(props.Text or "Action")
	btn.LayoutOrder = props.LayoutOrder or 0
	btn.ZIndex = props.ZIndex or ((parent.ZIndex or 10) + 2)
	addCorner(btn, 8)

	local st
	if isPrimary then
		btn.BackgroundColor3 = PALETTE.MoltenGold
		btn.TextColor3 = PALETTE.ObsidianBlack
		local g = Instance.new("UIGradient", btn)
		g.Rotation = 90
		g.Color = ColorSequence.new(PALETTE.MoltenGold, PALETTE.ChampagneGold)
		st = addStroke(btn, PALETTE.IceWhite, 1.1, 0.45)
	else
		btn.BackgroundColor3 = PALETTE.ObsidianBlack
		btn.TextColor3 = PALETTE.ChampagneGold
		st = addStroke(btn, PALETTE.MoltenGold, 1.1, 0.35)
	end

	local sc = Instance.new("UIScale", btn)
	sc.Scale = 1

	btn.MouseEnter:Connect(function()
		TweenService:Create(st, TWEEN.Fast, { Color = isPrimary and PALETTE.MoltenGold or PALETTE.ElectricPurple, Transparency = 0.05 }):Play()
		if not isPrimary then
			TweenService:Create(btn, TWEEN.Fast, { BackgroundColor3 = PALETTE.MidnightPurple }):Play()
		end
	end)
	btn.MouseLeave:Connect(function()
		TweenService:Create(st, TWEEN.Fast, { Color = isPrimary and PALETTE.IceWhite or PALETTE.MoltenGold, Transparency = isPrimary and 0.45 or 0.35 }):Play()
		if not isPrimary then
			TweenService:Create(btn, TWEEN.Fast, { BackgroundColor3 = PALETTE.ObsidianBlack }):Play()
		end
		TweenService:Create(sc, TWEEN.Fast, { Scale = 1 }):Play()
	end)
	btn.MouseButton1Down:Connect(function()
		TweenService:Create(sc, TWEEN.Fast, { Scale = 0.96 }):Play()
	end)
	btn.MouseButton1Up:Connect(function()
		TweenService:Create(sc, TWEEN.Fast, { Scale = 1 }):Play()
	end)

	if type(props.OnClick) == "function" then
		btn.MouseButton1Click:Connect(function() props.OnClick(btn) end)
	end
	return btn
end

-- Staggered Entrance Animation for panels
local function playStaggeredEntrance(container)
	if not State.EffectsEnabled then return end
	local idx = 0
	for _, child in ipairs(container:GetChildren()) do
		if child:IsA("GuiObject") and child.Visible then
			idx = idx + 1
			local sc = child:FindFirstChild("EntranceScale") or Instance.new("UIScale", child)
			sc.Name = "EntranceScale"
			sc.Scale = 0.96
			task.delay((idx - 1) * 0.045, function()
				if sc and sc.Parent then
					TweenService:Create(sc, TWEEN.Smooth, { Scale = 1 }):Play()
				end
			end)
		end
	end
end

-- ========================================================================= --
-- [SECTION 6 : BUILD MASTER RESPONSIVE WINDOW & ANIMATED BACKGROUND]
-- ========================================================================= --
local ScreenGui = Instance.new("ScreenGui")
ScreenGui.Name = GUI_NAME
ScreenGui.ResetOnSpawn = false
ScreenGui.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
ScreenGui.IgnoreGuiInset = true
ScreenGui.Parent = GUI_ROOT

local function computeWindowSize()
	local cam = workspace.CurrentCamera
	local vp = (cam and cam.ViewportSize) or Vector2.new(1280, 720)
	local w = math.clamp(math.floor(vp.X * 0.86), 340, 780)
	local h = math.clamp(math.floor(vp.Y * 0.84), 380, 580)
	return w, h
end

local initW, initH = computeWindowSize()

local MainFrame = Instance.new("Frame", ScreenGui)
MainFrame.Name = "ObsidianEclipse_Window"
MainFrame.Size = UDim2.fromOffset(initW, initH)
MainFrame.Position = UDim2.fromScale(0.5, 0.5)
MainFrame.AnchorPoint = Vector2.new(0.5, 0.5)
MainFrame.BackgroundColor3 = PALETTE.ObsidianBlack
MainFrame.BorderSizePixel = 0
MainFrame.ClipsDescendants = true
MainFrame.Active = true
MainFrame.ZIndex = 10
addCorner(MainFrame, 14)

local mainStroke = addStroke(MainFrame, PALETTE.ElectricPurple, 1.6, 0.15)
local mainStrokeGrad = Instance.new("UIGradient", mainStroke)
mainStrokeGrad.Color = ColorSequence.new(PALETTE.RoyalViolet, PALETTE.MoltenGold)
table.insert(FX.RoyalBorders, { grad = mainStrokeGrad, stroke = mainStroke, speed = 24 })

-- Deep Black & Purple Background Gradient
local bgGrad = Instance.new("UIGradient", MainFrame)
bgGrad.Rotation = 135
bgGrad.Color = ColorSequence.new({
	ColorSequenceKeypoint.new(0.0, PALETTE.ObsidianBlack),
	ColorSequenceKeypoint.new(0.55, Color3.fromRGB(16, 9, 32)),
	ColorSequenceKeypoint.new(1.0, PALETTE.MidnightPurple),
})

-- Animated Background Layer (Eclipse, Cosmic Dust, Rays, Waves, Vignette)
local BgLayer = Instance.new("Frame", MainFrame)
BgLayer.Name = "AnimatedCosmicBackground"
BgLayer.Size = UDim2.fromScale(1, 1)
BgLayer.BackgroundTransparency = 1
BgLayer.ClipsDescendants = true
BgLayer.ZIndex = 11

-- Eclipse Lighting Behind Profile Header
for i, cfg in ipairs({
	{ sz = 280, col = PALETTE.RoyalViolet,    trans = 0.72, st = 2.0 },
	{ sz = 220, col = PALETTE.ElectricPurple, trans = 0.62, st = 1.6 },
	{ sz = 160, col = PALETTE.MoltenGold,     trans = 0.80, st = 1.2 },
}) do
	local ring = Instance.new("Frame", BgLayer)
	ring.Name = "EclipseHalo_" .. i
	ring.Size = UDim2.fromOffset(cfg.sz, cfg.sz)
	ring.Position = UDim2.new(0.5, 0, 0.18, 0)
	ring.AnchorPoint = Vector2.new(0.5, 0.5)
	ring.BackgroundColor3 = cfg.col
	ring.BackgroundTransparency = 0.94
	ring.BorderSizePixel = 0
	ring.ZIndex = 11
	addCorner(ring, 999)
	local st = addStroke(ring, cfg.col, cfg.st, cfg.trans)
	table.insert(FX.EclipseRings, { obj = ring, stroke = st, baseTrans = cfg.trans, baseSz = cfg.sz })
end

-- Subtle Animated Light Rays
for i = 1, 3 do
	local ray = Instance.new("Frame", BgLayer)
	ray.Size = UDim2.new(0.14, 0, 1.8, 0)
	ray.Position = UDim2.new(0.2 * i, 0, -0.4, 0)
	ray.Rotation = 25 + i * 8
	ray.BackgroundColor3 = (i == 2) and PALETTE.MoltenGold or PALETTE.RoyalViolet
	ray.BackgroundTransparency = 0.95
	ray.BorderSizePixel = 0
	ray.ZIndex = 11
	table.insert(FX.Rays, { obj = ray, baseX = 0.2 * i, phase = i * 1.8 })
end

-- Cosmic Particles, Golden Dust & Violet Fragments
for i = 1, 24 do
	local pt = Instance.new("Frame", BgLayer)
	local isGold = (i % 3 == 0)
	local sz = isGold and math.random(2, 3) or math.random(3, 5)
	pt.Size = UDim2.fromOffset(sz, sz)
	pt.BackgroundColor3 = isGold and PALETTE.MoltenGold or ((i % 2 == 0) and PALETTE.ElectricPurple or PALETTE.IceWhite)
	pt.BackgroundTransparency = 0.4
	pt.BorderSizePixel = 0
	pt.Rotation = isGold and 0 or 45
	pt.ZIndex = 12
	if isGold then addCorner(pt, 99) end
	table.insert(FX.Particles, {
		obj = pt,
		x = math.random(4, 96) / 100,
		spd = 0.025 + math.random(1, 8) / 220,
		off = math.random(),
		sway = math.random(1, 4) / 100,
		tier = (i <= 8) and "LOW" or ((i <= 16) and "MEDIUM" or "ULTRA"),
	})
end

-- Phantom Outer Edge Lighting
for _, edge in ipairs({
	{ s = UDim2.new(1, 0, 0, 3), p = UDim2.new(0, 0, 0, 0) },
	{ s = UDim2.new(1, 0, 0, 3), p = UDim2.new(0, 0, 1, -3) },
}) do
	local ph = Instance.new("Frame", BgLayer)
	ph.Size = edge.s
	ph.Position = edge.p
	ph.BackgroundColor3 = PALETTE.ElectricPurple
	ph.BackgroundTransparency = 0.72
	ph.BorderSizePixel = 0
	ph.ZIndex = 12
	table.insert(FX.PhantomEdges, ph)
end

-- ========================================================================= --
-- [SECTION 7 : DRAGGABLE TOP CONTROL BAR (QUALITY, FX, CINEMATIC, UNLOAD)]
-- ========================================================================= --
local TopBar = Instance.new("Frame", MainFrame)
TopBar.Name = "TopControlBar"
TopBar.Size = UDim2.new(1, 0, 0, 42)
TopBar.BackgroundColor3 = PALETTE.ObsidianBlack
TopBar.BackgroundTransparency = 0.15
TopBar.BorderSizePixel = 0
TopBar.Active = true
TopBar.ZIndex = 30

local topTitle = Instance.new("TextLabel", TopBar)
topTitle.Size = UDim2.new(0.46, 0, 1, 0)
topTitle.Position = UDim2.new(0, 14, 0, 0)
topTitle.BackgroundTransparency = 1
topTitle.Font = Enum.Font.GothamBold
topTitle.TextSize = 12
topTitle.TextColor3 = PALETTE.MoltenGold
topTitle.TextXAlignment = Enum.TextXAlignment.Left
topTitle.Text = "OBSIDIAN ECLIPSE  |  " .. State.ModeSource
topTitle.ClipsDescendants = true
topTitle.ZIndex = 31

local ctrlRow = Instance.new("Frame", TopBar)
ctrlRow.Size = UDim2.new(0.52, -10, 1, 0)
ctrlRow.Position = UDim2.new(0.48, 0, 0, 0)
ctrlRow.BackgroundTransparency = 1
ctrlRow.ZIndex = 31

local ctrlLay = Instance.new("UIListLayout", ctrlRow)
ctrlLay.FillDirection = Enum.FillDirection.Horizontal
ctrlLay.HorizontalAlignment = Enum.HorizontalAlignment.Right
ctrlLay.VerticalAlignment = Enum.VerticalAlignment.Center
ctrlLay.Padding = UDim.new(0, 5)

local function makeTopCtrlBtn(text, w, col, onClick)
	local b = Instance.new("TextButton", ctrlRow)
	b.Size = UDim2.fromOffset(w, 24)
	b.BackgroundColor3 = PALETTE.MetallicCard
	b.AutoButtonColor = false
	b.Font = Enum.Font.GothamBold
	b.TextSize = 9
	b.TextColor3 = col or PALETTE.IceWhite
	b.Text = text
	b.ZIndex = 32
	addCorner(b, 6)
	addStroke(b, col or PALETTE.RoyalViolet, 1, 0.45)
	b.MouseButton1Click:Connect(function() onClick(b) end)
	return b
end

-- Forward declare refresh
local renderActiveTab

-- Trigger Rare Cinematic Effect
makeTopCtrlBtn("ECLIPSE FX", 68, PALETTE.MoltenGold, function()
	State.CinematicActive = true
	State.CinematicTimer = 2.8
end)

-- Quality Switcher (LOW / MEDIUM / ULTRA)
local qualities = { "LOW", "MEDIUM", "ULTRA" }
local qIdx = 3
makeTopCtrlBtn("ULTRA", 52, PALETTE.ElectricPurple, function(btn)
	qIdx = (qIdx % #qualities) + 1
	State.Quality = qualities[qIdx]
	btn.Text = State.Quality
	for _, pt in ipairs(FX.Particles) do
		if State.Quality == "LOW" then pt.obj.Visible = (pt.tier == "LOW")
		elseif State.Quality == "MEDIUM" then pt.obj.Visible = (pt.tier ~= "ULTRA")
		else pt.obj.Visible = true end
	end
end)

-- Enable / Disable Effects
makeTopCtrlBtn("FX: ON", 48, PALETTE.OnlineGreen, function(btn)
	State.EffectsEnabled = not State.EffectsEnabled
	btn.Text = State.EffectsEnabled and "FX: ON" or "FX: OFF"
	btn.TextColor3 = State.EffectsEnabled and PALETTE.OnlineGreen or PALETTE.MutedText
	BgLayer.Visible = State.EffectsEnabled
end)

-- Reset
makeTopCtrlBtn("RESET", 44, PALETTE.ChampagneGold, function()
	State.ActiveTab = "Overview"
	State.EffectsEnabled = true
	State.Quality = "ULTRA"
	BgLayer.Visible = true
	MainFrame.Position = UDim2.fromScale(0.5, 0.5)
	if renderActiveTab then renderActiveTab() end
end)

-- Unload (Complete Cleanup)
makeTopCtrlBtn("X", 26, Color3.fromRGB(255, 72, 92), function()
	for _, c in ipairs(Connections) do pcall(function() c:Disconnect() end) end
	table.clear(Connections)
	ScreenGui:Destroy()
end)

-- Smooth Dragging on TopBar (PC + Mobile Touch)
do
	local dragging, dragInput, startPos, origPos = false, nil, nil, nil
	TopBar.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			dragging = true; dragInput = inp; startPos = inp.Position; origPos = MainFrame.Position
			inp.Changed:Connect(function()
				if inp.UserInputState == Enum.UserInputState.End then dragging = false; dragInput = nil end
			end)
		end
	end)
	trackConn(UserInputService.InputChanged:Connect(function(inp)
		if dragging and (inp == dragInput or inp.UserInputType == Enum.UserInputType.MouseMovement) then
			local d = inp.Position - startPos
			MainFrame.Position = UDim2.new(origPos.X.Scale, origPos.X.Offset + d.X, origPos.Y.Scale, origPos.Y.Offset + d.Y)
		end
	end))
end

-- ========================================================================= --
-- [SECTION 8 : MAIN SCROLLABLE PROFILE BODY]
-- ========================================================================= --
local BodyScroll = Instance.new("ScrollingFrame", MainFrame)
BodyScroll.Name = "ProfileBodyScroll"
BodyScroll.Size = UDim2.new(1, 0, 1, -42)
BodyScroll.Position = UDim2.new(0, 0, 0, 42)
BodyScroll.BackgroundTransparency = 1
BodyScroll.BorderSizePixel = 0
BodyScroll.ScrollBarThickness = 3
BodyScroll.ScrollBarImageColor3 = PALETTE.MoltenGold
BodyScroll.AutomaticCanvasSize = Enum.AutomaticSize.Y
BodyScroll.CanvasSize = UDim2.new(0, 0, 0, 0)
BodyScroll.ZIndex = 15

local bodyLay = Instance.new("UIListLayout", BodyScroll)
bodyLay.Padding = UDim.new(0, 12)
bodyLay.SortOrder = Enum.SortOrder.LayoutOrder
addPadding(BodyScroll, 10, 14, 18, 14)

-- ========================================================================= --
-- [SECTION 9 : PROFILE MAIN HEADER (ROYAL CONTROL CENTER — AVATAR UNTOUCHED)]
-- ========================================================================= --
local HeaderPanel = createLuxuryPanel(BodyScroll, {
	Name = "ProfileMainHeader",
	LayoutOrder = 1,
	FixedHeight = true,
	Size = UDim2.new(1, 0, 0, 128),
	Sweep = true,
	UseList = false,
	Padding = false,
	ZIndex = 16,
})

-- Plain, 100% Untouched Avatar Image (No frames, rings, wings, crowns, or overlays)
local PlainAvatar = Instance.new("ImageLabel", HeaderPanel)
PlainAvatar.Name = "UntouchedAvatarImage"
PlainAvatar.Size = UDim2.fromOffset(76, 76)
PlainAvatar.Position = UDim2.new(0, 18, 0.5, -38)
PlainAvatar.BackgroundColor3 = PALETTE.ObsidianBlack
PlainAvatar.BorderSizePixel = 0
PlainAvatar.ScaleType = Enum.ScaleType.Crop
PlainAvatar.Image = "rbxthumb://type=AvatarHeadShot&id=" .. tostring(LocalPlayer.UserId) .. "&w=150&h=150"
PlainAvatar.ZIndex = 18
addCorner(PlainAvatar, 999)

-- Typography Block
local TitleBlock = Instance.new("Frame", HeaderPanel)
TitleBlock.Size = UDim2.new(1, -240, 1, -24)
TitleBlock.Position = UDim2.new(0, 110, 0, 12)
TitleBlock.BackgroundTransparency = 1
TitleBlock.ZIndex = 18

local UserNameLbl = Instance.new("TextLabel", TitleBlock)
UserNameLbl.Size = UDim2.new(1, 0, 0, 26)
UserNameLbl.BackgroundTransparency = 1
UserNameLbl.Font = Enum.Font.GothamBold
UserNameLbl.TextSize = 20
UserNameLbl.TextColor3 = PALETTE.MoltenGold
UserNameLbl.TextXAlignment = Enum.TextXAlignment.Left
UserNameLbl.ClipsDescendants = true
UserNameLbl.Text = LocalPlayer.DisplayName
UserNameLbl.ZIndex = 19

local uGrad = Instance.new("UIGradient", UserNameLbl)
uGrad.Rotation = 90
uGrad.Color = ColorSequence.new(PALETTE.IceWhite, PALETTE.MoltenGold)

local SubLbl = Instance.new("TextLabel", TitleBlock)
SubLbl.Size = UDim2.new(1, 0, 0, 16)
SubLbl.Position = UDim2.new(0, 0, 0, 28)
SubLbl.BackgroundTransparency = 1
SubLbl.Font = Enum.Font.GothamMedium
SubLbl.TextSize = 11
SubLbl.TextColor3 = PALETTE.ChampagneGold
SubLbl.TextXAlignment = Enum.TextXAlignment.Left
SubLbl.Text = "@" .. LocalPlayer.Name .. "  •  UID: " .. tostring(LocalPlayer.UserId)
SubLbl.ZIndex = 19

local RankPill = Instance.new("TextLabel", TitleBlock)
RankPill.Size = UDim2.fromOffset(146, 20)
RankPill.Position = UDim2.new(0, 0, 0, 50)
RankPill.BackgroundColor3 = PALETTE.MidnightPurple
RankPill.Font = Enum.Font.GothamBold
RankPill.TextSize = 9
RankPill.TextColor3 = PALETTE.MoltenGold
RankPill.Text = "✦ OBSIDIAN SOVEREIGN"
RankPill.ZIndex = 19
addCorner(RankPill, 6)
addStroke(RankPill, PALETTE.MoltenGold, 1, 0.35)

local StatusLbl = Instance.new("TextLabel", TitleBlock)
StatusLbl.Size = UDim2.new(1, 0, 0, 16)
StatusLbl.Position = UDim2.new(0, 0, 0, 76)
StatusLbl.BackgroundTransparency = 1
StatusLbl.Font = Enum.Font.GothamBold
StatusLbl.TextSize = 10
StatusLbl.TextColor3 = PALETTE.OnlineGreen
StatusLbl.TextXAlignment = Enum.TextXAlignment.Left
StatusLbl.Text = "● ONLINE  |  OBSIDIAN ECLIPSE THEME"
StatusLbl.ZIndex = 19

-- Header Primary & Secondary Action Buttons
local HeaderActions = Instance.new("Frame", HeaderPanel)
HeaderActions.Size = UDim2.new(0, 118, 0, 72)
HeaderActions.Position = UDim2.new(1, -132, 0.5, -36)
HeaderActions.BackgroundTransparency = 1
HeaderActions.ZIndex = 19
local haLay = Instance.new("UIListLayout", HeaderActions)
haLay.Padding = UDim.new(0, 8)
haLay.VerticalAlignment = Enum.VerticalAlignment.Center

createPremiumButton(HeaderActions, {
	Size = UDim2.new(1, 0, 0, 30),
	Variant = "primary",
	Text = "ECLIPSE PULSE",
	TextSize = 10,
	OnClick = function()
		State.CinematicActive = true
		State.CinematicTimer = 2.8
	end,
})

createPremiumButton(HeaderActions, {
	Size = UDim2.new(1, 0, 0, 30),
	Variant = "secondary",
	Text = "SHARE PROFILE",
	TextSize = 10,
	OnClick = function(btn)
		btn.Text = "COPIED ID!"
		if type(setclipboard) == "function" then pcall(setclipboard, tostring(LocalPlayer.UserId)) end
		task.delay(1.5, function() if btn and btn.Parent then btn.Text = "SHARE PROFILE" end end)
	end,
})

-- ========================================================================= --
-- [SECTION 10 : PROFILE NAVIGATION TABS]
-- ========================================================================= --
local TabList = { "Overview", "About", "Friends", "Statistics", "Achievements", "Activity" }

local TabBar = Instance.new("ScrollingFrame", BodyScroll)
TabBar.Name = "NavigationTabs"
TabBar.Size = UDim2.new(1, 0, 0, 38)
TabBar.BackgroundColor3 = PALETTE.DarkGlass
TabBar.BackgroundTransparency = 0.1
TabBar.BorderSizePixel = 0
TabBar.ScrollBarThickness = 0
TabBar.ScrollingDirection = Enum.ScrollingDirection.X
TabBar.AutomaticCanvasSize = Enum.AutomaticSize.X
TabBar.CanvasSize = UDim2.new(0, 0, 0, 0)
TabBar.LayoutOrder = 2
TabBar.ZIndex = 16
addCorner(TabBar, 10)
addStroke(TabBar, PALETTE.RoyalViolet, 1, 0.4)
addPadding(TabBar, 4, 6, 4, 6)

local tabLay = Instance.new("UIListLayout", TabBar)
tabLay.FillDirection = Enum.FillDirection.Horizontal
tabLay.Padding = UDim.new(0, 6)
tabLay.VerticalAlignment = Enum.VerticalAlignment.Center

local TabButtons = {}

-- Dynamic Tab Content Host
local TabContent = Instance.new("Frame", BodyScroll)
TabContent.Name = "TabContentHost"
TabContent.Size = UDim2.new(1, 0, 0, 0)
TabContent.AutomaticSize = Enum.AutomaticSize.Y
TabContent.BackgroundTransparency = 1
TabContent.LayoutOrder = 3
TabContent.ZIndex = 16
local tcLay = Instance.new("UIListLayout", TabContent)
tcLay.Padding = UDim.new(0, 10)
tcLay.SortOrder = Enum.SortOrder.LayoutOrder

-- ========================================================================= --
-- [SECTION 11 : SECTION RENDERERS (ABOUT, STATS, FRIENDS, ACHIEVEMENTS)]
-- ========================================================================= --
local function renderAboutSection(parent, order)
	local card = createLuxuryPanel(parent, { Name = "AboutMePanel", LayoutOrder = order, Sweep = true, ZIndex = 17 })

	local head = Instance.new("TextLabel", card)
	head.Size = UDim2.new(1, 0, 0, 20); head.BackgroundTransparency = 1
	head.Font = Enum.Font.GothamBold; head.TextSize = 13; head.TextColor3 = PALETTE.MoltenGold
	head.TextXAlignment = Enum.TextXAlignment.Left; head.Text = "◈  ABOUT ME"; head.LayoutOrder = 1; head.ZIndex = 18

	addSeparator(card, 2, 18)

	local bio = Instance.new("TextLabel", card)
	bio.Size = UDim2.new(1, 0, 0, 0); bio.AutomaticSize = Enum.AutomaticSize.Y; bio.BackgroundTransparency = 1
	bio.Font = Enum.Font.Gotham; bio.TextSize = 11; bio.TextColor3 = PALETTE.IceWhite
	bio.TextXAlignment = Enum.TextXAlignment.Left; bio.TextWrapped = true; bio.LayoutOrder = 3; bio.ZIndex = 18
	bio.Text = "Obsidian Eclipse profile showcase. This standalone preview demonstrates the dark luxury glassmorphism, metallic gold typography, and cosmic atmosphere without altering your Roblox avatar."

	local meta = Instance.new("TextLabel", card)
	meta.Size = UDim2.new(1, 0, 0, 16); meta.BackgroundTransparency = 1
	meta.Font = Enum.Font.GothamMedium; meta.TextSize = 10; meta.TextColor3 = PALETTE.MutedText
	meta.TextXAlignment = Enum.TextXAlignment.Left; meta.LayoutOrder = 4; meta.ZIndex = 18
	meta.Text = "Account Age: " .. tostring(LocalPlayer.AccountAge) .. " Days  •  Theme: Obsidian Eclipse (Preview Mode)"
end

local function renderStatsSection(parent, order)
	local wrap = createLuxuryPanel(parent, { Name = "StatisticsPanel", LayoutOrder = order, ZIndex = 17 })

	local head = Instance.new("TextLabel", wrap)
	head.Size = UDim2.new(1, 0, 0, 20); head.BackgroundTransparency = 1
	head.Font = Enum.Font.GothamBold; head.TextSize = 13; head.TextColor3 = PALETTE.MoltenGold
	head.TextXAlignment = Enum.TextXAlignment.Left; head.Text = "❖  PROFILE STATISTICS (SAMPLE PREVIEW)"; head.LayoutOrder = 1; head.ZIndex = 18
	addSeparator(wrap, 2, 18)

	local gridWrap = Instance.new("Frame", wrap)
	gridWrap.Size = UDim2.new(1, 0, 0, 0); gridWrap.AutomaticSize = Enum.AutomaticSize.Y; gridWrap.BackgroundTransparency = 1; gridWrap.LayoutOrder = 3; gridWrap.ZIndex = 18
	local grid = Instance.new("UIGridLayout", gridWrap)
	grid.CellSize = UDim2.new(0.32, -4, 0, 68)
	grid.CellPadding = UDim2.new(0, 8, 0, 8)
	grid.HorizontalAlignment = Enum.HorizontalAlignment.Center

	local stats = {
		{ icon = "★", label = "FRIENDS",       val = tostring(#Players:GetPlayers() - 1) .. " In Server" },
		{ icon = "◈", label = "FOLLOWERS",     val = "Sample: 1.4K" },
		{ icon = "✦", label = "FOLLOWING",     val = "Sample: 128" },
		{ icon = "◉", label = "PROFILE VIEWS", val = "Sample: 8.9K" },
		{ icon = "⚡", label = "ACTIVITY",      val = "Active Now" },
		{ icon = "♛", label = "ACHIEVEMENTS",  val = "Sample: 24" },
	}

	for idx, st in ipairs(stats) do
		local c = Instance.new("Frame", gridWrap)
		c.BackgroundColor3 = PALETTE.MetallicCard
		c.BorderSizePixel = 0
		c.LayoutOrder = idx
		c.ZIndex = 19
		addCorner(c, 8)
		local stroke = addStroke(c, PALETTE.RoyalViolet, 1.1, 0.3)

		-- Animated top highlight line
		local line = Instance.new("Frame", c)
		line.Size = UDim2.new(0.6, 0, 0, 2)
		line.Position = UDim2.new(0.2, 0, 0, 0)
		line.BackgroundColor3 = PALETTE.MoltenGold
		line.BorderSizePixel = 0
		line.ZIndex = 20

		local ic = Instance.new("TextLabel", c)
		ic.Size = UDim2.fromOffset(22, 22); ic.Position = UDim2.new(0, 8, 0, 8); ic.BackgroundTransparency = 1
		ic.Font = Enum.Font.GothamBold; ic.TextSize = 14; ic.TextColor3 = PALETTE.ElectricPurple; ic.Text = st.icon; ic.ZIndex = 20

		local val = Instance.new("TextLabel", c)
		val.Size = UDim2.new(1, -16, 0, 20); val.Position = UDim2.new(0, 8, 0, 28); val.BackgroundTransparency = 1
		val.Font = Enum.Font.GothamBold; val.TextSize = 12; val.TextColor3 = PALETTE.MoltenGold; val.TextXAlignment = Enum.TextXAlignment.Left; val.Text = st.val; val.ZIndex = 20

		local lbl = Instance.new("TextLabel", c)
		lbl.Size = UDim2.new(1, -16, 0, 14); lbl.Position = UDim2.new(0, 8, 0, 48); lbl.BackgroundTransparency = 1
		lbl.Font = Enum.Font.GothamMedium; lbl.TextSize = 9; lbl.TextColor3 = PALETTE.MutedText; lbl.TextXAlignment = Enum.TextXAlignment.Left; lbl.Text = st.label; lbl.ZIndex = 20

		c.MouseEnter:Connect(function()
			TweenService:Create(stroke, TWEEN.Fast, { Color = PALETTE.MoltenGold, Transparency = 0 }):Play()
			TweenService:Create(c, TWEEN.Fast, { BackgroundColor3 = PALETTE.MetallicHover }):Play()
		end)
		c.MouseLeave:Connect(function()
			TweenService:Create(stroke, TWEEN.Fast, { Color = PALETTE.RoyalViolet, Transparency = 0.3 }):Play()
			TweenService:Create(c, TWEEN.Fast, { BackgroundColor3 = PALETTE.MetallicCard }):Play()
		end)
	end
end

local function renderFriendsSection(parent, order)
	local wrap = createLuxuryPanel(parent, { Name = "FriendsPanel", LayoutOrder = order, ZIndex = 17 })

	local head = Instance.new("TextLabel", wrap)
	head.Size = UDim2.new(1, 0, 0, 20); head.BackgroundTransparency = 1
	head.Font = Enum.Font.GothamBold; head.TextSize = 13; head.TextColor3 = PALETTE.MoltenGold
	head.TextXAlignment = Enum.TextXAlignment.Left; head.Text = "✦  SERVER PLAYERS & CONNECTIONS"; head.LayoutOrder = 1; head.ZIndex = 18
	addSeparator(wrap, 2, 18)

	local gridWrap = Instance.new("Frame", wrap)
	gridWrap.Size = UDim2.new(1, 0, 0, 0); gridWrap.AutomaticSize = Enum.AutomaticSize.Y; gridWrap.BackgroundTransparency = 1; gridWrap.LayoutOrder = 3; gridWrap.ZIndex = 18
	local grid = Instance.new("UIGridLayout", gridWrap)
	grid.CellSize = UDim2.new(0.485, 0, 0, 52)
	grid.CellPadding = UDim2.new(0, 8, 0, 8)

	local count = 0
	for _, plr in ipairs(Players:GetPlayers()) do
		if plr ~= LocalPlayer and count < 6 then
			count = count + 1
			local fCard = Instance.new("Frame", gridWrap)
			fCard.BackgroundColor3 = PALETTE.MetallicCard
			fCard.BorderSizePixel = 0
			fCard.ZIndex = 19
			addCorner(fCard, 8)
			local st = addStroke(fCard, PALETTE.RoyalViolet, 1, 0.4)

			local av = Instance.new("ImageLabel", fCard)
			av.Size = UDim2.fromOffset(34, 34); av.Position = UDim2.new(0, 8, 0.5, -17)
			av.BackgroundColor3 = PALETTE.ObsidianBlack; av.ScaleType = Enum.ScaleType.Crop
			av.Image = "rbxthumb://type=AvatarHeadShot&id=" .. tostring(plr.UserId) .. "&w=150&h=150"; av.ZIndex = 20
			addCorner(av, 999)

			local dot = Instance.new("Frame", fCard)
			dot.Size = UDim2.fromOffset(8, 8); dot.Position = UDim2.new(1, -14, 0.5, -4)
			dot.BackgroundColor3 = PALETTE.OnlineGreen; dot.BorderSizePixel = 0; dot.ZIndex = 20
			addCorner(dot, 99)

			local nm = Instance.new("TextLabel", fCard)
			nm.Size = UDim2.new(1, -70, 0, 18); nm.Position = UDim2.new(0, 48, 0, 8); nm.BackgroundTransparency = 1
			nm.Font = Enum.Font.GothamBold; nm.TextSize = 11; nm.TextColor3 = PALETTE.IceWhite; nm.TextXAlignment = Enum.TextXAlignment.Left; nm.ClipsDescendants = true; nm.Text = plr.DisplayName; nm.ZIndex = 20

			local un = Instance.new("TextLabel", fCard)
			un.Size = UDim2.new(1, -70, 0, 14); un.Position = UDim2.new(0, 48, 0, 26); un.BackgroundTransparency = 1
			un.Font = Enum.Font.Gotham; un.TextSize = 9; un.TextColor3 = PALETTE.ChampagneGold; un.TextXAlignment = Enum.TextXAlignment.Left; un.ClipsDescendants = true; un.Text = "@" .. plr.Name; un.ZIndex = 20

			fCard.MouseEnter:Connect(function() TweenService:Create(st, TWEEN.Fast, { Color = PALETTE.MoltenGold, Transparency = 0.1 }):Play() end)
			fCard.MouseLeave:Connect(function() TweenService:Create(st, TWEEN.Fast, { Color = PALETTE.RoyalViolet, Transparency = 0.4 }):Play() end)
		end
	end

	if count == 0 then
		local empty = Instance.new("TextLabel", wrap)
		empty.Size = UDim2.new(1, 0, 0, 24); empty.BackgroundTransparency = 1; empty.Font = Enum.Font.Gotham; empty.TextSize = 11
		empty.TextColor3 = PALETTE.MutedText; empty.Text = "No other players currently in this server."; empty.LayoutOrder = 4; empty.ZIndex = 18
	end
end

local function renderAchievementsSection(parent, order)
	local wrap = createLuxuryPanel(parent, { Name = "AchievementsPanel", LayoutOrder = order, ZIndex = 17 })

	local head = Instance.new("TextLabel", wrap)
	head.Size = UDim2.new(1, 0, 0, 20); head.BackgroundTransparency = 1
	head.Font = Enum.Font.GothamBold; head.TextSize = 13; head.TextColor3 = PALETTE.MoltenGold
	head.TextXAlignment = Enum.TextXAlignment.Left; head.Text = "♛  ACHIEVEMENTS SHOWCASE (SAMPLE PREVIEW)"; head.LayoutOrder = 1; head.ZIndex = 18
	addSeparator(wrap, 2, 18)

	local samples = {
		{ title = "Eclipse Pioneer",   rarity = "MYTHIC PREVIEW",  desc = "Sample showcase slot for rare profile milestones.", rare = true },
		{ title = "Cosmic Architect",  rarity = "LEGENDARY SAMPLE", desc = "Demonstrates illuminated purple-gold achievement framing.", rare = true },
		{ title = "Obsidian Vanguard", rarity = "EPIC SAMPLE",      desc = "Placeholder card — does not invent real Roblox badge ownership.", rare = false },
	}

	for idx, a in ipairs(samples) do
		local row = Instance.new("Frame", wrap)
		row.Size = UDim2.new(1, 0, 0, 54); row.BackgroundColor3 = PALETTE.MetallicCard; row.BorderSizePixel = 0; row.LayoutOrder = idx + 2; row.ZIndex = 18
		addCorner(row, 8)
		addStroke(row, a.rare and PALETTE.MoltenGold or PALETTE.RoyalViolet, a.rare and 1.3 or 1.0, a.rare and 0.15 or 0.4)

		local icBox = Instance.new("Frame", row)
		icBox.Size = UDim2.fromOffset(36, 36); icBox.Position = UDim2.new(0, 9, 0.5, -18); icBox.BackgroundColor3 = PALETTE.MidnightPurple; icBox.ZIndex = 19
		addCorner(icBox, 8); addStroke(icBox, PALETTE.MoltenGold, 1, 0.3)

		local icLbl = Instance.new("TextLabel", icBox)
		icLbl.Size = UDim2.fromScale(1, 1); icLbl.BackgroundTransparency = 1; icLbl.Font = Enum.Font.GothamBold; icLbl.TextSize = 15
		icLbl.TextColor3 = a.rare and PALETTE.MoltenGold or PALETTE.ElectricPurple; icLbl.Text = a.rare and "✦" or "◈"; icLbl.ZIndex = 20

		local tLbl = Instance.new("TextLabel", row)
		tLbl.Size = UDim2.new(1, -155, 0, 18); tLbl.Position = UDim2.new(0, 54, 0, 8); tLbl.BackgroundTransparency = 1
		tLbl.Font = Enum.Font.GothamBold; tLbl.TextSize = 11; tLbl.TextColor3 = PALETTE.MoltenGold; tLbl.TextXAlignment = Enum.TextXAlignment.Left; tLbl.Text = a.title; tLbl.ZIndex = 19

		local dLbl = Instance.new("TextLabel", row)
		dLbl.Size = UDim2.new(1, -64, 0, 16); dLbl.Position = UDim2.new(0, 54, 0, 28); dLbl.BackgroundTransparency = 1
		dLbl.Font = Enum.Font.Gotham; dLbl.TextSize = 9; dLbl.TextColor3 = PALETTE.MutedText; dLbl.TextXAlignment = Enum.TextXAlignment.Left; dLbl.ClipsDescendants = true; dLbl.Text = a.desc; dLbl.ZIndex = 19

		local rTag = Instance.new("TextLabel", row)
		rTag.Size = UDim2.fromOffset(96, 18); rTag.Position = UDim2.new(1, -104, 0, 8); rTag.BackgroundColor3 = PALETTE.ObsidianBlack
		rTag.Font = Enum.Font.GothamBold; rTag.TextSize = 8; rTag.TextColor3 = a.rare and PALETTE.RareGlow or PALETTE.ElectricPurple; rTag.Text = a.rarity; rTag.ZIndex = 19
		addCorner(rTag, 5); addStroke(rTag, a.rare and PALETTE.MoltenGold or PALETTE.ElectricPurple, 1, 0.4)
	end
end

local function renderActivitySection(parent, order)
	local wrap = createLuxuryPanel(parent, { Name = "ActivityPanel", LayoutOrder = order, ZIndex = 17 })
	local head = Instance.new("TextLabel", wrap)
	head.Size = UDim2.new(1, 0, 0, 20); head.BackgroundTransparency = 1
	head.Font = Enum.Font.GothamBold; head.TextSize = 13; head.TextColor3 = PALETTE.MoltenGold
	head.TextXAlignment = Enum.TextXAlignment.Left; head.Text = "⚡  RECENT ACTIVITY"; head.LayoutOrder = 1; head.ZIndex = 18
	addSeparator(wrap, 2, 18)

	local info = Instance.new("TextLabel", wrap)
	info.Size = UDim2.new(1, 0, 0, 0); info.AutomaticSize = Enum.AutomaticSize.Y; info.BackgroundTransparency = 1
	info.Font = Enum.Font.Gotham; info.TextSize = 11; info.TextColor3 = PALETTE.IceWhite; info.TextWrapped = true; info.TextXAlignment = Enum.TextXAlignment.Left; info.LayoutOrder = 3; info.ZIndex = 18
	info.Text = "• Currently active in PlaceId: " .. tostring(game.PlaceId) .. "\n• Obsidian Eclipse theme engine running smoothly."
end

-- ========================================================================= --
-- [SECTION 12 : TAB SWITCHING & RENDERING]
-- ========================================================================= --
renderActiveTab = function()
	for _, ch in ipairs(TabContent:GetChildren()) do
		if not ch:IsA("UIListLayout") then ch:Destroy() end
	end

	for name, data in pairs(TabButtons) do
		local isAct = (name == State.ActiveTab)
		TweenService:Create(data.btn, TWEEN.Fast, {
			BackgroundColor3 = isAct and PALETTE.MidnightPurple or PALETTE.ObsidianBlack,
			TextColor3 = isAct and PALETTE.IceWhite or PALETTE.ChampagneGold,
		}):Play()
		data.underline.Visible = isAct
	end

	if State.ActiveTab == "Overview" then
		renderAboutSection(TabContent, 1)
		renderStatsSection(TabContent, 2)
		renderFriendsSection(TabContent, 3)
		renderAchievementsSection(TabContent, 4)
	elseif State.ActiveTab == "About" then
		renderAboutSection(TabContent, 1)
	elseif State.ActiveTab == "Friends" then
		renderFriendsSection(TabContent, 1)
	elseif State.ActiveTab == "Statistics" then
		renderStatsSection(TabContent, 1)
	elseif State.ActiveTab == "Achievements" then
		renderAchievementsSection(TabContent, 1)
	elseif State.ActiveTab == "Activity" then
		renderActivitySection(TabContent, 1)
	end

	playStaggeredEntrance(TabContent)
end

for idx, tabName in ipairs(TabList) do
	local tb = Instance.new("TextButton", TabBar)
	tb.Size = UDim2.fromOffset(92, 28)
	tb.BackgroundColor3 = PALETTE.ObsidianBlack
	tb.AutoButtonColor = false
	tb.Font = Enum.Font.GothamBold
	tb.TextSize = 10
	tb.TextColor3 = PALETTE.ChampagneGold
	tb.Text = tabName
	tb.LayoutOrder = idx
	tb.ZIndex = 17
	addCorner(tb, 6)

	local ul = Instance.new("Frame", tb)
	ul.Size = UDim2.new(0.8, 0, 0, 2)
	ul.Position = UDim2.new(0.1, 0, 1, -2)
	ul.BackgroundColor3 = PALETTE.MoltenGold
	ul.BorderSizePixel = 0
	ul.Visible = false
	ul.ZIndex = 18
	local ulGrad = Instance.new("UIGradient", ul)
	ulGrad.Color = ColorSequence.new(PALETTE.MoltenGold, PALETTE.ElectricPurple)

	TabButtons[tabName] = { btn = tb, underline = ul }
	tb.MouseButton1Click:Connect(function()
		State.ActiveTab = tabName
		renderActiveTab()
	end)
end

renderActiveTab()

-- ========================================================================= --
-- [SECTION 13 : RESPONSIVE VIEWPORT LISTENER & EFFICIENT ANIMATION LOOP]
-- ========================================================================= --
local cam = workspace.CurrentCamera
if cam then
	trackConn(cam:GetPropertyChangedSignal("ViewportSize"):Connect(function()
		local w, h = computeWindowSize()
		MainFrame.Size = UDim2.fromOffset(w, h)
	end))
end

local elapsed = 0
trackConn(RunService.RenderStepped:Connect(function(dt)
	if not State.EffectsEnabled or not ScreenGui.Parent then return end
	dt = math.min(dt, 0.05)
	elapsed = elapsed + dt

	local boost = 1.0
	if State.CinematicActive then
		State.CinematicTimer = State.CinematicTimer - dt
		boost = 3.2
		if State.CinematicTimer <= 0 then
			State.CinematicActive = false
		end
	end

	-- A. Eclipse Pulse
	for i, e in ipairs(FX.EclipseRings) do
		local wave = (math.sin(elapsed * 1.8 * boost + i) + 1) * 0.5
		e.stroke.Transparency = math.clamp(e.baseTrans - wave * (State.CinematicActive and 0.35 or 0.14), 0.15, 0.92)
		local sz = e.baseSz + wave * (State.CinematicActive and 28 or 10)
		e.obj.Size = UDim2.fromOffset(sz, sz)
	end

	-- B. Golden Sweeps across panels
	for _, s in ipairs(FX.Sweeps) do
		if s.beam and s.beam.Parent then
			local prog = (elapsed * 0.28 * boost + s.phase) % 1
			s.beam.Position = UDim2.new(-0.4 + prog * 1.85, 0, -0.6, 0)
			s.beam.BackgroundTransparency = State.CinematicActive and 0.72 or 0.88
		end
	end

	-- C. Cosmic Dust & Particles
	for _, p in ipairs(FX.Particles) do
		if p.obj.Visible then
			local prog = (elapsed * p.spd * boost + p.off) % 1
			p.obj.Position = UDim2.new(p.x + math.sin(elapsed + p.off * 10) * p.sway, 0, 1.04 - prog * 1.1, 0)
			p.obj.BackgroundTransparency = 1 - (math.sin(prog * math.pi) * 0.75)
		end
	end

	-- D. Royal Rotating Borders
	for _, rb in ipairs(FX.RoyalBorders) do
		if rb.grad and rb.grad.Parent then
			rb.grad.Rotation = (elapsed * rb.speed * boost) % 360
		end
	end

	-- E. Phantom Edge Lighting
	local phPulse = (math.sin(elapsed * 2.2 * boost) + 1) * 0.5
	for _, ph in ipairs(FX.PhantomEdges) do
		ph.BackgroundTransparency = 0.55 + (1 - phPulse) * 0.35
	end
end))

ScreenGui.Destroying:Connect(function()
	for _, c in ipairs(Connections) do pcall(function() c:Disconnect() end) end
	table.clear(Connections)
end)

print("[OBSIDIAN ECLIPSE — INFINITY GOD TIER] Profile Theme Loaded Successfully!")
