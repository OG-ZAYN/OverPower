-- ========================================================================= --
--  OMEGA DARK EMPEROR — ABSOLUTE GOD TIER (COSMETIC DP DECORATION SYSTEM)
--  COMPATIBLE: DELTA EXECUTOR | PC | MOBILE | TABLET | UNIVERSAL EXECUTORS
--  STRICT RULE: Original DP remains 100% untouched, uncovered & unmodified.
-- ========================================================================= --

local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local UserInputService = game:GetService("UserInputService")

local LocalPlayer = Players.LocalPlayer
if not LocalPlayer then return end

-- Safe GUI container for Delta & universal executors
local function getGuiRoot()
	if type(gethui) == "function" then
		local ok, hui = pcall(gethui)
		if ok and hui then return hui end
	end
	local okCG, cg = pcall(function() return game:GetService("CoreGui") end)
	if okCG and cg then return cg end
	return LocalPlayer:WaitForChild("PlayerGui")
end

local guiRoot = getGuiRoot()
local GUI_NAME = "OmegaDarkEmperor_GodTier_UI"

-- Complete cleanup of any prior instance
local oldGui = guiRoot:FindFirstChild(GUI_NAME)
if oldGui then oldGui:Destroy() end

-- ========================================================================= --
-- [COLOR PALETTE]
-- ========================================================================= --
local C = {
	ObsidianBlack  = Color3.fromRGB(8, 7, 13),     -- #08070D
	TitaniumBlack  = Color3.fromRGB(23, 21, 31),   -- #17151F
	MoltenGold     = Color3.fromRGB(255, 208, 47), -- #FFD02F
	DarkGold       = Color3.fromRGB(155, 104, 27), -- #9B681B
	ElectricPurple = Color3.fromRGB(160, 0, 255),  -- #A000FF
	PlasmaViolet   = Color3.fromRGB(101, 0, 255),  -- #6500FF
	BloodRed       = Color3.fromRGB(255, 23, 61),  -- #FF173D
	WhiteEnergy    = Color3.fromRGB(245, 239, 255),-- #F5EFFF
	Surface        = Color3.fromRGB(16, 14, 24),
	SurfaceAlt     = Color3.fromRGB(26, 22, 38),
	TextMuted      = Color3.fromRGB(162, 152, 194),
}

-- ========================================================================= --
-- [MODULAR DECORATION ENGINE : OMEGA DARK EMPEROR — ABSOLUTE GOD TIER]
-- All elements live strictly OUTSIDE the circular DP boundary and sit behind
-- the DP's ZIndex so the avatar image is mathematically impossible to cover.
-- ========================================================================= --
local function CreateOmegaDarkEmperor(dpContainer)
	local existing = dpContainer:FindFirstChild("OmegaDarkEmperor_Decor")
	if existing then existing:Destroy() end

	-- Place entire decoration root BEHIND the DP image (dpZ - 10)
	local dpZ = dpContainer.ZIndex or 30
	local baseZ = math.max(2, dpZ - 12)

	local decorRoot = Instance.new("Frame")
	decorRoot.Name = "OmegaDarkEmperor_Decor"
	decorRoot.Size = UDim2.fromScale(1, 1)
	decorRoot.Position = UDim2.fromScale(0.5, 0.5)
	decorRoot.AnchorPoint = Vector2.new(0.5, 0.5)
	decorRoot.BackgroundTransparency = 1
	decorRoot.ClipsDescendants = false
	decorRoot.ZIndex = baseZ
	decorRoot.Parent = dpContainer

	local state = {
		Enabled = true,
		Mode = "IDLE",      -- "IDLE" | "POWER" | "ULTIMATE"
		Quality = "GOD",    -- "LOW" | "MED" | "GOD"
		UltimateTimer = 0,
		WaveProgress = 0,
		SweepProgress = 0,
	}

	-- Responsive stroke registry (auto-scales with DP size)
	local scaledStrokes = {}
	local function addStroke(parentObj, ratio, color, trans)
		local st = Instance.new("UIStroke")
		st.Color = color
		st.Transparency = trans or 0
		st.ApplyStrokeMode = Enum.ApplyStrokeMode.Border
		st.Thickness = math.max(1, dpContainer.AbsoluteSize.X * ratio)
		st.Parent = parentObj
		table.insert(scaledStrokes, { stroke = st, ratio = ratio })
		return st
	end

	local function updateResponsiveStrokes()
		local sz = math.max(40, dpContainer.AbsoluteSize.X)
		for _, item in ipairs(scaledStrokes) do
			if item.stroke and item.stroke.Parent then
				item.stroke.Thickness = math.max(1, sz * item.ratio)
			end
		end
	end

	local function makeCircle(parent, name, scale, z)
		local f = Instance.new("Frame")
		f.Name = name
		f.Size = UDim2.fromScale(scale, scale)
		f.Position = UDim2.fromScale(0.5, 0.5)
		f.AnchorPoint = Vector2.new(0.5, 0.5)
		f.BackgroundTransparency = 1
		f.BorderSizePixel = 0
		f.ZIndex = z
		f.Parent = parent
		Instance.new("UICorner", f).CornerRadius = UDim.new(1, 0)
		return f
	end

	-- Quality-gated groups
	local medQualityObjs = {}
	local godQualityObjs = {}

	-- ===================================================================== --
	-- [EXTREME ORNAMENT : TWO SYMMETRICAL DARK-METAL WINGS (OUTSIDE DP)]
	-- ===================================================================== --
	local wingsHolder = Instance.new("Frame")
	wingsHolder.Name = "SymmetricalEmperorWings"
	wingsHolder.Size = UDim2.fromScale(1, 1)
	wingsHolder.Position = UDim2.fromScale(0.5, 0.5)
	wingsHolder.AnchorPoint = Vector2.new(0.5, 0.5)
	wingsHolder.BackgroundTransparency = 1
	wingsHolder.ZIndex = baseZ + 1
	wingsHolder.Parent = decorRoot

	local wingPivots = {}
	local featherSpecs = {
		{ len = 0.62, thick = 0.11, yOff = -0.22, angle = -24, vein = true  },
		{ len = 0.72, thick = 0.12, yOff = -0.06, angle = -8,  vein = true  },
		{ len = 0.64, thick = 0.11, yOff =  0.10, angle =  10, vein = true  },
		{ len = 0.50, thick = 0.09, yOff =  0.25, angle =  26, vein = false },
		{ len = 0.36, thick = 0.08, yOff =  0.37, angle =  40, vein = false },
	}

	for _, side in ipairs({ -1, 1 }) do
		local pivot = Instance.new("Frame")
		pivot.Name = (side == -1) and "LeftWingPivot" or "RightWingPivot"
		pivot.Size = UDim2.fromScale(1, 1)
		pivot.Position = UDim2.fromScale(0.5, 0.5)
		pivot.AnchorPoint = Vector2.new(0.5, 0.5)
		pivot.BackgroundTransparency = 1
		pivot.ZIndex = baseZ + 1
		pivot.Parent = wingsHolder

		for idx, fs in ipairs(featherSpecs) do
			local blade = Instance.new("Frame")
			blade.Name = "WingBlade_" .. idx
			blade.Size = UDim2.fromScale(fs.len, fs.thick)
			blade.AnchorPoint = Vector2.new(side == -1 and 1 or 0, 0.5)
			-- Anchored strictly outside the DP (0.5 +/- 0.56)
			blade.Position = UDim2.fromScale(0.5 + side * 0.56, 0.5 + fs.yOff)
			blade.Rotation = fs.angle * side
			blade.BackgroundColor3 = C.TitaniumBlack
			blade.BorderSizePixel = 0
			blade.ZIndex = baseZ + 1
			blade.Parent = pivot
			Instance.new("UICorner", blade).CornerRadius = UDim.new(0.28, 0)

			local bGrad = Instance.new("UIGradient", blade)
			bGrad.Rotation = side == -1 and 180 or 0
			bGrad.Color = ColorSequence.new({
				ColorSequenceKeypoint.new(0.0, C.ObsidianBlack),
				ColorSequenceKeypoint.new(0.55, C.TitaniumBlack),
				ColorSequenceKeypoint.new(1.0, Color3.fromRGB(40, 34, 58)),
			})
			addStroke(blade, 0.013, C.DarkGold, 0.15)

			-- Molten gold razor trim along top edge of each wing blade
			local trim = Instance.new("Frame", blade)
			trim.Size = UDim2.fromScale(0.88, 0.16)
			trim.Position = UDim2.fromScale(0.5, 0.12)
			trim.AnchorPoint = Vector2.new(0.5, 0)
			trim.BackgroundColor3 = C.MoltenGold
			trim.BackgroundTransparency = 0.25
			trim.BorderSizePixel = 0
			trim.ZIndex = baseZ + 2
			Instance.new("UICorner", trim).CornerRadius = UDim.new(1, 0)

			-- Electric purple energy vein inside primary blades
			if fs.vein then
				local vein = Instance.new("Frame", blade)
				vein.Size = UDim2.fromScale(0.68, 0.18)
				vein.Position = UDim2.fromScale(0.5, 0.55)
				vein.AnchorPoint = Vector2.new(0.5, 0.5)
				vein.BackgroundColor3 = C.ElectricPurple
				vein.BackgroundTransparency = 0.2
				vein.BorderSizePixel = 0
				vein.ZIndex = baseZ + 2
				Instance.new("UICorner", vein).CornerRadius = UDim.new(1, 0)
			end
		end

		table.insert(wingPivots, { obj = pivot, side = side })
	end

	-- ===================================================================== --
	-- [ENERGY WAVE & DRAMATIC PURPLE-GOLD LIGHT SWEEP (POWER & ULTIMATE)]
	-- ===================================================================== --
	local powerWaveRing = makeCircle(decorRoot, "PowerEnergyWave", 1.10, baseZ + 2)
	local powerWaveStroke = addStroke(powerWaveRing, 0.032, C.ElectricPurple, 1)
	local powerWaveGrad = Instance.new("UIGradient", powerWaveStroke)
	powerWaveGrad.Color = ColorSequence.new(C.ElectricPurple, C.MoltenGold)

	local sweepMask = makeCircle(decorRoot, "UltimateSweepMask", 1.56, baseZ + 9)
	sweepMask.ClipsDescendants = true
	local sweepBeam = Instance.new("Frame", sweepMask)
	sweepBeam.Size = UDim2.fromScale(0.28, 1.8)
	sweepBeam.Position = UDim2.fromScale(-0.45, 0.5)
	sweepBeam.AnchorPoint = Vector2.new(0.5, 0.5)
	sweepBeam.Rotation = 25
	sweepBeam.BackgroundColor3 = C.WhiteEnergy
	sweepBeam.BackgroundTransparency = 1
	sweepBeam.BorderSizePixel = 0
	sweepBeam.ZIndex = baseZ + 9
	local sweepGrad = Instance.new("UIGradient", sweepBeam)
	sweepGrad.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.0, C.ElectricPurple),
		ColorSequenceKeypoint.new(0.5, C.MoltenGold),
		ColorSequenceKeypoint.new(1.0, C.PlasmaViolet),
	})
	sweepGrad.Transparency = NumberSequence.new({
		NumberSequenceKeypoint.new(0.0, 1),
		NumberSequenceKeypoint.new(0.5, 0.15),
		NumberSequenceKeypoint.new(1.0, 1),
	})

	-- ===================================================================== --
	-- [LAYER 4 : FLOATING ORBIT (3 INDEPENDENT ORBITAL ARCS + SATELLITES)]
	-- ===================================================================== --
	local orbits = {}
	local orbitConfigs = {
		{ scale = 1.40, speed =  22, col = C.ElectricPurple, satCol = C.MoltenGold,   ratio = 0.014, tier = "MED" },
		{ scale = 1.50, speed = -34, col = C.MoltenGold,     satCol = C.ElectricPurple, ratio = 0.012, tier = "GOD" },
		{ scale = 1.60, speed =  16, col = C.PlasmaViolet,   satCol = C.BloodRed,     ratio = 0.011, tier = "GOD" },
	}

	for idx, oc in ipairs(orbitConfigs) do
		local arc = makeCircle(decorRoot, "FloatingOrbitArc_" .. idx, oc.scale, baseZ + 3)
		local st = addStroke(arc, oc.ratio, Color3.fromRGB(255, 255, 255), 0.1)
		local grad = Instance.new("UIGradient", st)
		grad.Color = ColorSequence.new(oc.col, C.WhiteEnergy)
		-- Transparency sequence creates distinct segmented orbital arcs
		grad.Transparency = NumberSequence.new({
			NumberSequenceKeypoint.new(0.00, 0.10),
			NumberSequenceKeypoint.new(0.26, 0.15),
			NumberSequenceKeypoint.new(0.32, 1.00),
			NumberSequenceKeypoint.new(0.52, 1.00),
			NumberSequenceKeypoint.new(0.58, 0.15),
			NumberSequenceKeypoint.new(0.84, 0.10),
			NumberSequenceKeypoint.new(0.90, 1.00),
			NumberSequenceKeypoint.new(1.00, 1.00),
		})

		-- Small metallic satellite on each orbit
		local sat = Instance.new("Frame", arc)
		sat.Size = UDim2.fromScale(0.045, 0.045)
		sat.Position = UDim2.fromScale(1.0, 0.5)
		sat.AnchorPoint = Vector2.new(0.5, 0.5)
		sat.Rotation = 45
		sat.BackgroundColor3 = C.TitaniumBlack
		sat.BorderSizePixel = 0
		sat.ZIndex = baseZ + 4
		Instance.new("UIAspectRatioConstraint", sat)
		addStroke(sat, 0.010, oc.satCol, 0)

		-- Glowing energy particle opposite the satellite
		local pOrb = Instance.new("Frame", arc)
		pOrb.Size = UDim2.fromScale(0.032, 0.032)
		pOrb.Position = UDim2.fromScale(0.0, 0.5)
		pOrb.AnchorPoint = Vector2.new(0.5, 0.5)
		pOrb.BackgroundColor3 = C.WhiteEnergy
		pOrb.BorderSizePixel = 0
		pOrb.ZIndex = baseZ + 4
		Instance.new("UIAspectRatioConstraint", pOrb)
		Instance.new("UICorner", pOrb).CornerRadius = UDim.new(1, 0)
		addStroke(pOrb, 0.012, oc.col, 0.25)

		if oc.tier == "MED" then table.insert(medQualityObjs, arc)
		elseif oc.tier == "GOD" then table.insert(godQualityObjs, arc) end

		table.insert(orbits, { obj = arc, speed = oc.speed })
	end

	-- ===================================================================== --
	-- [LAYER 1 : OUTER EMPEROR RING (BLACK TITANIUM + 12 ARMOR SEGMENTS)]
	-- ===================================================================== --
	local outerEmperorRing = makeCircle(decorRoot, "Layer1_OuterEmperorRing", 1.26, baseZ + 4)
	addStroke(outerEmperorRing, 0.046, C.TitaniumBlack, 0)

	-- Intricate golden engraved double hairlines on the titanium ring
	local engravedOuter = makeCircle(outerEmperorRing, "GoldEngravedOuter", 1.03, baseZ + 5)
	local engOutSt = addStroke(engravedOuter, 0.010, Color3.fromRGB(255, 255, 255), 0.08)
	local engOutGrad = Instance.new("UIGradient", engOutSt)
	engOutGrad.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.0, C.DarkGold),
		ColorSequenceKeypoint.new(0.3, C.MoltenGold),
		ColorSequenceKeypoint.new(0.5, C.WhiteEnergy),
		ColorSequenceKeypoint.new(0.7, C.MoltenGold),
		ColorSequenceKeypoint.new(1.0, C.DarkGold),
	})

	local engravedInner = makeCircle(outerEmperorRing, "GoldEngravedInner", 0.96, baseZ + 5)
	addStroke(engravedInner, 0.009, C.DarkGold, 0.2)

	-- 12 separated mechanical armor segments with sharp outward ornamental extensions
	local armorSegments = {}
	for i = 1, 12 do
		local deg = (i - 1) * 30
		local rad = math.rad(deg)
		local seg = Instance.new("Frame", outerEmperorRing)
		seg.Name = "ArmorSegment_" .. i
		seg.Size = UDim2.fromScale(0.105, 0.065)
		seg.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.50, 0.5 + math.sin(rad) * 0.50)
		seg.AnchorPoint = Vector2.new(0.5, 0.5)
		seg.Rotation = deg + 90
		seg.BackgroundColor3 = C.ObsidianBlack
		seg.BorderSizePixel = 0
		seg.ZIndex = baseZ + 5
		Instance.new("UICorner", seg).CornerRadius = UDim.new(0.18, 0)
		addStroke(seg, 0.009, C.MoltenGold, 0.25)

		-- Sharp outward spike on every second armor segment
		if i % 2 == 1 then
			local spike = Instance.new("Frame", seg)
			spike.Size = UDim2.fromScale(0.35, 0.85)
			spike.Position = UDim2.fromScale(0.5, -0.35)
			spike.AnchorPoint = Vector2.new(0.5, 0.5)
			spike.Rotation = 45
			spike.BackgroundColor3 = C.TitaniumBlack
			spike.BorderSizePixel = 0
			spike.ZIndex = baseZ + 4
			addStroke(spike, 0.008, C.MoltenGold, 0.15)
		end
		table.insert(armorSegments, { obj = seg, rad = rad })
	end

	-- ===================================================================== --
	-- [LAYER 2 : ENERGY RING (ELECTRIC VIOLET + LIGHTNING STREAKS + GLOW)]
	-- ===================================================================== --
	local energyGlow = makeCircle(decorRoot, "Layer2_EnergyGlow", 1.18, baseZ + 3)
	local energyGlowSt = addStroke(energyGlow, 0.055, C.PlasmaViolet, 0.65)

	local energyRing = makeCircle(decorRoot, "Layer2_EnergyRing", 1.14, baseZ + 6)
	local energySt = addStroke(energyRing, 0.026, Color3.fromRGB(255, 255, 255), 0.02)
	local energyGrad = Instance.new("UIGradient", energySt)
	energyGrad.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.00, C.PlasmaViolet),
		ColorSequenceKeypoint.new(0.22, C.ElectricPurple),
		ColorSequenceKeypoint.new(0.32, C.WhiteEnergy),
		ColorSequenceKeypoint.new(0.42, C.ElectricPurple),
		ColorSequenceKeypoint.new(0.75, C.PlasmaViolet),
		ColorSequenceKeypoint.new(0.88, C.WhiteEnergy),
		ColorSequenceKeypoint.new(1.00, C.PlasmaViolet),
	})

	-- Small lightning-like visual streaks around Layer 2
	local lightningLayer = makeCircle(decorRoot, "Layer2_LightningStreaks", 1.17, baseZ + 6)
	table.insert(medQualityObjs, lightningLayer)
	local lightningStreaks = {}
	for i = 1, 8 do
		local deg = (i - 1) * 45 + 12
		local rad = math.rad(deg)
		local bolt = Instance.new("Frame", lightningLayer)
		bolt.Size = UDim2.fromScale(0.085, 0.014)
		bolt.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.50, 0.5 + math.sin(rad) * 0.50)
		bolt.AnchorPoint = Vector2.new(0.5, 0.5)
		bolt.Rotation = deg + 78
		bolt.BackgroundColor3 = C.WhiteEnergy
		bolt.BackgroundTransparency = 0.7
		bolt.BorderSizePixel = 0
		bolt.ZIndex = baseZ + 6
		addStroke(bolt, 0.008, C.ElectricPurple, 0.2)
		table.insert(lightningStreaks, { obj = bolt, phase = i * 0.9 })
	end

	-- ===================================================================== --
	-- [LAYER 3 : INNER ROYAL BORDER (MOLTEN GOLD + ENGRAVINGS + GEMSTONES)]
	-- ===================================================================== --
	local innerRoyalBorder = makeCircle(decorRoot, "Layer3_InnerRoyalBorder", 1.045, baseZ + 7)
	local innerGoldSt = addStroke(innerRoyalBorder, 0.020, Color3.fromRGB(255, 255, 255), 0)
	local innerGoldGrad = Instance.new("UIGradient", innerGoldSt)
	innerGoldGrad.Color = ColorSequence.new({
		ColorSequenceKeypoint.new(0.0, C.DarkGold),
		ColorSequenceKeypoint.new(0.25, C.MoltenGold),
		ColorSequenceKeypoint.new(0.5, C.WhiteEnergy),
		ColorSequenceKeypoint.new(0.75, C.MoltenGold),
		ColorSequenceKeypoint.new(1.0, C.DarkGold),
	})

	-- 8 small gemstones distributed around Layer 3 circumference
	for i = 1, 8 do
		local rad = math.rad((i - 1) * 45)
		local gem = Instance.new("Frame", innerRoyalBorder)
		gem.Size = UDim2.fromScale(0.036, 0.036)
		gem.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.505, 0.5 + math.sin(rad) * 0.505)
		gem.AnchorPoint = Vector2.new(0.5, 0.5)
		gem.Rotation = 45
		gem.BackgroundColor3 = (i % 2 == 0) and C.BloodRed or C.ElectricPurple
		gem.BorderSizePixel = 0
		gem.ZIndex = baseZ + 8
		Instance.new("UIAspectRatioConstraint", gem)
		addStroke(gem, 0.007, C.MoltenGold, 0)
	end

	-- ===================================================================== --
	-- [EXTREME ORNAMENTS : CROWNS, CRYSTALS, EMBLEMS, CRESCENTS, FRAGS, RUNES]
	-- ===================================================================== --
	local ornamentLayer = Instance.new("Frame", decorRoot)
	ornamentLayer.Name = "ExtremeOrnamentsLayer"
	ornamentLayer.Size = UDim2.fromScale(1, 1)
	ornamentLayer.Position = UDim2.fromScale(0.5, 0.5)
	ornamentLayer.AnchorPoint = Vector2.new(0.5, 0.5)
	ornamentLayer.BackgroundTransparency = 1
	ornamentLayer.ZIndex = baseZ + 8

	-- 1. FOUR SHARP ROYAL CROWN-LIKE EXTENSIONS (Top, Right, Bottom, Left)
	local crowns = {}
	for i, deg in ipairs({ -90, 0, 90, 180 }) do
		local rad = math.rad(deg)
		local crown = Instance.new("Frame", ornamentLayer)
		crown.Name = "RoyalCrown_" .. i
		crown.Size = UDim2.fromScale(0.14, 0.14)
		crown.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.67, 0.5 + math.sin(rad) * 0.67)
		crown.AnchorPoint = Vector2.new(0.5, 0.5)
		crown.Rotation = deg + 45
		crown.BackgroundColor3 = C.ObsidianBlack
		crown.BorderSizePixel = 0
		crown.ZIndex = baseZ + 8
		Instance.new("UIAspectRatioConstraint", crown)
		addStroke(crown, 0.015, C.MoltenGold, 0)

		-- Blood red imperial core inside each crown
		local core = Instance.new("Frame", crown)
		core.Size = UDim2.fromScale(0.45, 0.45)
		core.Position = UDim2.fromScale(0.5, 0.5)
		core.AnchorPoint = Vector2.new(0.5, 0.5)
		core.BackgroundColor3 = C.BloodRed
		core.BorderSizePixel = 0
		core.ZIndex = baseZ + 9
		Instance.new("UICorner", core).CornerRadius = UDim.new(0.2, 0)

		table.insert(crowns, { obj = crown, rad = rad, baseDist = 0.67 })
	end

	-- 2. FOUR SMALL GOLDEN MECHANICAL EMBLEMS (45°, 135°, 225°, 315°)
	local emblems = {}
	for i, deg in ipairs({ 45, 135, 225, 315 }) do
		local rad = math.rad(deg)
		local emb = Instance.new("Frame", ornamentLayer)
		emb.Name = "GoldenEmblem_" .. i
		emb.Size = UDim2.fromScale(0.095, 0.095)
		emb.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.66, 0.5 + math.sin(rad) * 0.66)
		emb.AnchorPoint = Vector2.new(0.5, 0.5)
		emb.Rotation = deg
		emb.BackgroundColor3 = C.MoltenGold
		emb.BorderSizePixel = 0
		emb.ZIndex = baseZ + 8
		Instance.new("UIAspectRatioConstraint", emb)
		Instance.new("UICorner", emb).CornerRadius = UDim.new(0.22, 0)
		addStroke(emb, 0.012, C.ObsidianBlack, 0)

		local eGrad = Instance.new("UIGradient", emb)
		eGrad.Color = ColorSequence.new(C.WhiteEnergy, C.DarkGold)
		table.insert(emblems, { obj = emb, grad = eGrad, rad = rad, baseDist = 0.66 })
	end

	-- 3. SIX FLOATING DIAMOND-SHAPED PURPLE CRYSTALS
	local crystals = {}
	for i = 1, 6 do
		local deg = (i - 1) * 60 + 30
		local rad = math.rad(deg)
		local crys = Instance.new("Frame", ornamentLayer)
		crys.Name = "FloatingCrystal_" .. i
		crys.Size = UDim2.fromScale(0.082, 0.082)
		crys.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.78, 0.5 + math.sin(rad) * 0.78)
		crys.AnchorPoint = Vector2.new(0.5, 0.5)
		crys.Rotation = 45
		crys.BackgroundColor3 = C.ElectricPurple
		crys.BorderSizePixel = 0
		crys.ZIndex = baseZ + 8
		Instance.new("UIAspectRatioConstraint", crys)
		addStroke(crys, 0.011, C.WhiteEnergy, 0.2)

		local cGrad = Instance.new("UIGradient", crys)
		cGrad.Rotation = 135
		cGrad.Color = ColorSequence.new(C.WhiteEnergy, C.PlasmaViolet)

		table.insert(crystals, { obj = crys, rad = rad, baseDist = 0.78, phase = i * 1.05 })
	end

	-- 4. TWO FLOATING CRESCENT-SHAPED ORNAMENTS (Top-Right & Bottom-Left)
	local crescents = {}
	for idx, rot in ipairs({ -35, 145 }) do
		local cres = makeCircle(ornamentLayer, "CrescentOrnament_" .. idx, 1.44, baseZ + 7)
		cres.Rotation = rot
		local st = addStroke(cres, 0.022, C.MoltenGold, 0)
		local cg = Instance.new("UIGradient", st)
		cg.Color = ColorSequence.new(C.MoltenGold, C.WhiteEnergy)
		cg.Transparency = NumberSequence.new({
			NumberSequenceKeypoint.new(0.00, 1.0),
			NumberSequenceKeypoint.new(0.08, 0.0),
			NumberSequenceKeypoint.new(0.24, 0.0),
			NumberSequenceKeypoint.new(0.32, 1.0),
			NumberSequenceKeypoint.new(1.00, 1.0),
		})
		table.insert(medQualityObjs, cres)
		table.insert(crescents, { obj = cres, baseRot = rot, dir = (idx == 1) and 1 or -1 })
	end

	-- 5. TINY ROTATING METALLIC FRAGMENTS
	local fragLayer = Instance.new("Frame", ornamentLayer)
	fragLayer.Name = "MetallicFragments"
	fragLayer.Size = UDim2.fromScale(1, 1)
	fragLayer.BackgroundTransparency = 1
	fragLayer.ZIndex = baseZ + 7
	table.insert(godQualityObjs, fragLayer)

	local fragments = {}
	for i = 1, 8 do
		local rad = math.rad((i - 1) * 45 + 22.5)
		local f = Instance.new("Frame", fragLayer)
		f.Size = UDim2.fromScale(0.032, 0.018)
		f.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.86, 0.5 + math.sin(rad) * 0.86)
		f.AnchorPoint = Vector2.new(0.5, 0.5)
		f.BackgroundColor3 = (i % 2 == 0) and C.MoltenGold or C.TitaniumBlack
		f.BorderSizePixel = 0
		f.ZIndex = baseZ + 7
		addStroke(f, 0.006, C.DarkGold, 0.2)
		table.insert(fragments, { obj = f, rad = rad, spd = 50 + (i % 3) * 25 })
	end

	-- 6. GLOWING PURPLE RUNES AROUND THE BORDER (Sequential Illumination)
	local runeGlyphs = { "◈", "❖", "✦", "✧", "⬡", "◇", "✴", "✹" }
	local runes = {}
	for i, glyph in ipairs(runeGlyphs) do
		local rad = math.rad((i - 1) * 45 + 22.5)
		local rLbl = Instance.new("TextLabel", ornamentLayer)
		rLbl.Name = "PurpleRune_" .. i
		rLbl.Size = UDim2.fromScale(0.11, 0.11)
		rLbl.Position = UDim2.fromScale(0.5 + math.cos(rad) * 0.625, 0.5 + math.sin(rad) * 0.625)
		rLbl.AnchorPoint = Vector2.new(0.5, 0.5)
		rLbl.BackgroundTransparency = 1
		rLbl.Font = Enum.Font.GothamBold
		rLbl.TextScaled = true
		rLbl.TextColor3 = C.ElectricPurple
		rLbl.TextTransparency = 0.65
		rLbl.Text = glyph
		rLbl.ZIndex = baseZ + 9
		table.insert(runes, rLbl)
	end

	-- ===================================================================== --
	-- [CONTROLLER API : ON/OFF, QUALITY, MODE TRIGGERS]
	-- ===================================================================== --
	local controller = {}

	function controller.SetEnabled(isOn)
		state.Enabled = isOn == true
		decorRoot.Visible = state.Enabled
	end

	function controller.SetQuality(q)
		state.Quality = q
		local showMed = (q == "MED" or q == "GOD")
		local showGod = (q == "GOD")
		for _, obj in ipairs(medQualityObjs) do if obj and obj.Parent then obj.Visible = showMed end end
		for _, obj in ipairs(godQualityObjs) do if obj and obj.Parent then obj.Visible = showGod end end
	end

	function controller.SetMode(modeName)
		state.Mode = modeName
		if modeName == "POWER" then
			state.WaveProgress = 0
		elseif modeName == "ULTIMATE" then
			state.UltimateTimer = 3.2
			state.SweepProgress = 0
			state.WaveProgress = 0
		end
	end

	-- ===================================================================== --
	-- [MAIN ANIMATION LOOP (IDLE | POWER | ULTIMATE)]
	-- ===================================================================== --
	local sizeConn = dpContainer:GetPropertyChangedSignal("AbsoluteSize"):Connect(updateResponsiveStrokes)
	updateResponsiveStrokes()

	local t = 0
	local animConn = RunService.RenderStepped:Connect(function(dt)
		if not decorRoot or not decorRoot.Parent or not state.Enabled then return end
		dt = math.min(dt, 0.05)
		t = t + dt

		local isPower = (state.Mode == "POWER")
		local isUlt = (state.Mode == "ULTIMATE")

		-- Auto-return from ULTIMATE smoothly to IDLE
		if isUlt then
			state.UltimateTimer = state.UltimateTimer - dt
			if state.UltimateTimer <= 0 then
				state.Mode = "IDLE"
				isUlt = false
			end
		end

		local speedMult = isUlt and 4.0 or (isPower and 2.3 or 1.0)
		local spread = isUlt and 0.075 or (isPower and 0.045 or 0.0)

		-- Layer 1: Outer Emperor Ring slow rotation + golden reflections
		outerEmperorRing.Rotation = (outerEmperorRing.Rotation + dt * 10 * speedMult) % 360
		engOutGrad.Rotation = (t * 65 * speedMult) % 360

		-- Layer 2: Electric violet energy ring acceleration & pulsating glow
		energyGrad.Rotation = (energyGrad.Rotation + dt * 120 * speedMult) % 360
		local pulse = (math.sin(t * (isPower and 6 or 3)) + 1) * 0.5
		energyGlowSt.Transparency = (isUlt and 0.25 or (isPower and 0.35 or 0.58)) + (1 - pulse) * 0.22

		-- Lightning streaks flicker
		for _, b in ipairs(lightningStreaks) do
			local f = (math.sin(t * 9 * speedMult + b.phase) + 1) * 0.5
			b.obj.BackgroundTransparency = (f > 0.72) and 0.05 or 0.85
		end

		-- Layer 3: Molten gold reflections
		innerGoldGrad.Rotation = (-t * 50 * speedMult) % 360

		-- Layer 4: Three independent orbital arcs at different speeds
		for _, o in ipairs(orbits) do
			o.obj.Rotation = (o.obj.Rotation + dt * o.speed * speedMult) % 360
		end

		-- Symmetrical wings subtle breathing & outward flare in POWER/ULTIMATE
		for _, w in ipairs(wingPivots) do
			local breathe = math.sin(t * 2.0) * 2.2
			w.obj.Rotation = breathe * w.side
			w.obj.Position = UDim2.fromScale(0.5 + w.side * spread * 0.5, 0.5)
		end

		-- Royal crowns & golden mechanical emblems spread outward in POWER/ULTIMATE
		for _, cr in ipairs(crowns) do
			local d = cr.baseDist + spread
			cr.obj.Position = UDim2.fromScale(0.5 + math.cos(cr.rad) * d, 0.5 + math.sin(cr.rad) * d)
		end
		for _, em in ipairs(emblems) do
			local d = em.baseDist + spread
			em.obj.Position = UDim2.fromScale(0.5 + math.cos(em.rad) * d, 0.5 + math.sin(em.rad) * d)
			em.grad.Rotation = (t * 90 * speedMult) % 360
		end

		-- Six floating purple crystals bob slightly (flash bright white in ULTIMATE)
		for _, cr in ipairs(crystals) do
			local bob = math.sin(t * 2.4 + cr.phase) * 0.025
			local d = cr.baseDist + spread + bob
			cr.obj.Position = UDim2.fromScale(0.5 + math.cos(cr.rad) * d, 0.5 + math.sin(cr.rad) * d)
			cr.obj.BackgroundColor3 = (isUlt and math.sin(t * 18 + cr.phase) > 0) and C.WhiteEnergy or C.ElectricPurple
		end

		-- Crescents gentle sway
		for _, cs in ipairs(crescents) do
			cs.obj.Rotation = cs.baseRot + math.sin(t * 1.4) * 8 * cs.dir
		end

		-- Tiny metallic fragments spin
		for _, fr in ipairs(fragments) do
			fr.obj.Rotation = (fr.obj.Rotation + dt * fr.spd * speedMult) % 360
		end

		-- Runes illuminate sequentially one after another
		local activeRuneIdx = (math.floor(t * (isPower and 8 or 3.5)) % #runes) + 1
		for idx, rLbl in ipairs(runes) do
			if isUlt then
				rLbl.TextColor3 = C.MoltenGold
				rLbl.TextTransparency = 0.05
			elseif idx == activeRuneIdx then
				rLbl.TextColor3 = C.WhiteEnergy
				rLbl.TextTransparency = 0.0
			else
				rLbl.TextColor3 = C.ElectricPurple
				rLbl.TextTransparency = 0.62
			end
		end

		-- Circular expanding energy wave (POWER & ULTIMATE)
		if isPower or isUlt then
			state.WaveProgress = (state.WaveProgress + dt * (isUlt and 1.2 or 0.75)) % 1
			local wScale = 1.08 + state.WaveProgress * 0.72
			powerWaveRing.Size = UDim2.fromScale(wScale, wScale)
			powerWaveStroke.Transparency = 0.15 + state.WaveProgress * 0.85
		else
			powerWaveStroke.Transparency = 1
		end

		-- Dramatic purple-gold light sweep (ULTIMATE)
		if isUlt then
			state.SweepProgress = math.clamp(state.SweepProgress + dt * 0.85, 0, 1)
			sweepBeam.Position = UDim2.fromScale(-0.45 + state.SweepProgress * 1.9, 0.5)
			sweepBeam.BackgroundTransparency = (state.SweepProgress < 0.98) and 0.25 or 1
		else
			sweepBeam.BackgroundTransparency = 1
		end
	end)

	function controller.Destroy()
		if sizeConn then sizeConn:Disconnect() end
		if animConn then animConn:Disconnect() end
		if decorRoot and decorRoot.Parent then decorRoot:Destroy() end
	end

	decorRoot.Destroying:Connect(function()
		if sizeConn then sizeConn:Disconnect() end
		if animConn then animConn:Disconnect() end
	end)

	return controller
end

-- ========================================================================= --
-- [STANDALONE DELTA PREVIEW GUI WITH CONTROLS & COMPLETE CLEANUP]
-- ========================================================================= --
local screenGui = Instance.new("ScreenGui")
screenGui.Name = GUI_NAME
screenGui.ResetOnSpawn = false
screenGui.ZIndexBehavior = Enum.ZIndexBehavior.Sibling
screenGui.IgnoreGuiInset = true
screenGui.Parent = guiRoot

local main = Instance.new("Frame", screenGui)
main.Name = "EmperorWindow"
main.Size = UDim2.new(0, 380, 0, 440)
main.Position = UDim2.new(0.5, 0, 0.5, 0)
main.AnchorPoint = Vector2.new(0.5, 0.5)
main.BackgroundColor3 = C.ObsidianBlack
main.BorderSizePixel = 0
main.Active = true
main.ZIndex = 10
Instance.new("UICorner", main).CornerRadius = UDim.new(0, 14)

local mainStroke = Instance.new("UIStroke", main)
mainStroke.Color = C.MoltenGold
mainStroke.Thickness = 1.5
mainStroke.Transparency = 0.25

-- Draggable Header
local header = Instance.new("Frame", main)
header.Size = UDim2.new(1, 0, 0, 40)
header.BackgroundColor3 = C.TitaniumBlack
header.BorderSizePixel = 0
header.Active = true
header.ZIndex = 12
Instance.new("UICorner", header).CornerRadius = UDim.new(0, 14)

local hMask = Instance.new("Frame", header)
hMask.Size = UDim2.new(1, 0, 0, 14)
hMask.Position = UDim2.new(0, 0, 1, -14)
hMask.BackgroundColor3 = C.TitaniumBlack
hMask.BorderSizePixel = 0
hMask.ZIndex = 12

local title = Instance.new("TextLabel", header)
title.Size = UDim2.new(1, -50, 1, 0)
title.Position = UDim2.new(0, 14, 0, 0)
title.BackgroundTransparency = 1
title.Font = Enum.Font.GothamBold
title.TextSize = 12
title.TextColor3 = C.MoltenGold
title.TextXAlignment = Enum.TextXAlignment.Left
title.Text = "OMEGA DARK EMPEROR — GOD TIER"
title.ZIndex = 13

local closeBtn = Instance.new("TextButton", header)
closeBtn.Size = UDim2.new(0, 28, 0, 28)
closeBtn.Position = UDim2.new(1, -34, 0.5, -14)
closeBtn.BackgroundTransparency = 1
closeBtn.Font = Enum.Font.GothamBold
closeBtn.TextSize = 14
closeBtn.TextColor3 = C.TextMuted
closeBtn.Text = "X"
closeBtn.ZIndex = 13

-- Header Dragging (PC + Mobile)
local dragConn
do
	local dragging, dragInput, startPos, origPos = false, nil, nil, nil
	header.InputBegan:Connect(function(inp)
		if inp.UserInputType == Enum.UserInputType.MouseButton1 or inp.UserInputType == Enum.UserInputType.Touch then
			dragging = true; dragInput = inp; startPos = inp.Position; origPos = main.Position
			inp.Changed:Connect(function()
				if inp.UserInputState == Enum.UserInputState.End then dragging = false; dragInput = nil end
			end)
		end
	end)
	dragConn = UserInputService.InputChanged:Connect(function(inp)
		if dragging and (inp == dragInput or inp.UserInputType == Enum.UserInputType.MouseMovement) then
			local d = inp.Position - startPos
			main.Position = UDim2.new(origPos.X.Scale, origPos.X.Offset + d.X, origPos.Y.Scale, origPos.Y.Offset + d.Y)
		end
	end)
end

-- Preview Stage
local stage = Instance.new("Frame", main)
stage.Size = UDim2.new(1, -24, 0, 240)
stage.Position = UDim2.new(0, 12, 0, 48)
stage.BackgroundColor3 = Color3.fromRGB(11, 9, 18)
stage.BorderSizePixel = 0
stage.ClipsDescendants = true
stage.ZIndex = 11
Instance.new("UICorner", stage).CornerRadius = UDim.new(0, 10)
local stStroke = Instance.new("UIStroke", stage)
stStroke.Color = C.PlasmaViolet
stStroke.Transparency = 0.55

-- Existing DP Container (Default Medium 100x100)
local dpContainer = Instance.new("Frame", stage)
dpContainer.Name = "DPContainer"
dpContainer.Size = UDim2.fromOffset(100, 100)
dpContainer.Position = UDim2.fromScale(0.5, 0.5)
dpContainer.AnchorPoint = Vector2.new(0.5, 0.5)
dpContainer.BackgroundTransparency = 1
dpContainer.ZIndex = 30

-- Original Avatar Image (100% Untouched, Highest ZIndex inside DP)
local avatarImg = Instance.new("ImageLabel", dpContainer)
avatarImg.Name = "OriginalAvatarDP"
avatarImg.Size = UDim2.fromScale(1, 1)
avatarImg.BackgroundColor3 = C.TitaniumBlack
avatarImg.BorderSizePixel = 0
avatarImg.ScaleType = Enum.ScaleType.Crop
avatarImg.Image = "rbxthumb://type=AvatarHeadShot&id=" .. tostring(LocalPlayer.UserId) .. "&w=150&h=150"
avatarImg.ZIndex = 35
Instance.new("UICorner", avatarImg).CornerRadius = UDim.new(1, 0)

-- Attach Omega Dark Emperor Decoration
local emperor = CreateOmegaDarkEmperor(dpContainer)

-- Helper to create clean control rows
local function makeRow(yPos)
	local r = Instance.new("Frame", main)
	r.Size = UDim2.new(1, -24, 0, 30)
	r.Position = UDim2.new(0, 12, 0, yPos)
	r.BackgroundTransparency = 1
	r.ZIndex = 12
	local lay = Instance.new("UIListLayout", r)
	lay.FillDirection = Enum.FillDirection.Horizontal
	lay.HorizontalAlignment = Enum.HorizontalAlignment.Center
	lay.Padding = UDim.new(0, 6)
	return r
end

local function makeBtn(parent, text, widthScale, accentCol, onClick)
	local b = Instance.new("TextButton", parent)
	b.Size = UDim2.new(widthScale, -4, 1, 0)
	b.BackgroundColor3 = C.SurfaceAlt
	b.AutoButtonColor = false
	b.Font = Enum.Font.GothamBold
	b.TextSize = 10
	b.TextColor3 = C.WhiteEnergy
	b.Text = text
	b.ZIndex = 13
	Instance.new("UICorner", b).CornerRadius = UDim.new(0, 7)
	local st = Instance.new("UIStroke", b)
	st.Color = accentCol or C.MoltenGold
	st.Transparency = 0.45
	b.MouseButton1Click:Connect(function() onClick(b) end)
	return b
end

-- Row 1: Animation Modes (IDLE | POWER | ULTIMATE)
local rowAnim = makeRow(298)
makeBtn(rowAnim, "IDLE",     0.33, C.ElectricPurple, function() emperor.SetMode("IDLE") end)
makeBtn(rowAnim, "POWER",    0.33, C.MoltenGold,     function() emperor.SetMode("POWER") end)
makeBtn(rowAnim, "ULTIMATE", 0.33, C.BloodRed,       function() emperor.SetMode("ULTIMATE") end)

-- Row 2: DP Size Responsiveness (Small | Medium | Large)
local rowSize = makeRow(336)
makeBtn(rowSize, "Small (64px)",  0.33, C.TextMuted, function() dpContainer.Size = UDim2.fromOffset(64, 64) end)
makeBtn(rowSize, "Med (100px)",   0.33, C.TextMuted, function() dpContainer.Size = UDim2.fromOffset(100, 100) end)
makeBtn(rowSize, "Large (136px)", 0.33, C.TextMuted, function() dpContainer.Size = UDim2.fromOffset(136, 136) end)

-- Row 3: Quality & ON/OFF Toggle
local rowSys = makeRow(374)
local isOn = true
makeBtn(rowSys, "Decor: ON", 0.34, C.MoltenGold, function(btn)
	isOn = not isOn
	emperor.SetEnabled(isOn)
	btn.Text = isOn and "Decor: ON" or "Decor: OFF"
end)
makeBtn(rowSys, "LOW", 0.22, C.PlasmaViolet, function() emperor.SetQuality("LOW") end)
makeBtn(rowSys, "MED", 0.22, C.PlasmaViolet, function() emperor.SetQuality("MED") end)
makeBtn(rowSys, "GOD", 0.22, C.ElectricPurple, function() emperor.SetQuality("GOD") end)

-- Status Footer
local footer = Instance.new("TextLabel", main)
footer.Size = UDim2.new(1, -24, 0, 20)
footer.Position = UDim2.new(0, 12, 0, 412)
footer.BackgroundTransparency = 1
footer.Font = Enum.Font.GothamMedium
footer.TextSize = 10
footer.TextColor3 = C.TextMuted
footer.Text = "Avatar DP: 100% Untouched | All Ornaments Strictly Outside"
footer.ZIndex = 12

-- Complete Cleanup Handler
closeBtn.MouseButton1Click:Connect(function()
	emperor.Destroy()
	if dragConn then dragConn:Disconnect() end
	screenGui:Destroy()
end)

screenGui.Destroying:Connect(function()
	emperor.Destroy()
	if dragConn then dragConn:Disconnect() end
end)

print("[OMEGA DARK EMPEROR — GOD TIER] Loaded successfully!")
