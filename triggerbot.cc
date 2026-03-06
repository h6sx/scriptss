--// SERVICES
local Players = game:GetService("Players")
local RunService = game:GetService("RunService")
local UIS = game:GetService("UserInputService")
local VIM = game:GetService("VirtualInputManager")

local LocalPlayer = Players.LocalPlayer
local Mouse = LocalPlayer:GetMouse()
local Camera = workspace.CurrentCamera

--// LOAD UI LIBRARY
local Rayfield = loadstring(game:HttpGet('https://sirius.menu/rayfield'))()

--// WINDOW
local Window = Rayfield:CreateWindow({
   Name = "hellfire.cc",
   LoadingTitle = "hellfire.cc",
   LoadingSubtitle = "Triggerbot",
   ConfigurationSaving = {Enabled = false}
})

--// TAB
local MainTab = Window:CreateTab("Main", 4483362458)

--// VARIABLES
local triggerEnabled = false
local triggerDelay = 0.05

local teamCheck = false
local aliveCheck = false
local wallCheck = false

--// INDICATOR
local Indicator = MainTab:CreateLabel("Status: OFF")

--// WALL CHECK
local function isVisible(part)

	if not wallCheck then
		return true
	end

	local origin = Camera.CFrame.Position
	local direction = (part.Position - origin)

	local params = RaycastParams.new()
	params.FilterDescendantsInstances = {LocalPlayer.Character}
	params.FilterType = Enum.RaycastFilterType.Blacklist

	local result = workspace:Raycast(origin, direction, params)

	if result then
		return result.Instance:IsDescendantOf(part.Parent)
	end

	return true
end

--// TRIGGERBOT
RunService.RenderStepped:Connect(function()

	if not triggerEnabled then return end

	local target = Mouse.Target
	if not target then return end

	local character = target:FindFirstAncestorOfClass("Model")
	if not character then return end

	local player = Players:GetPlayerFromCharacter(character)
	if not player then return end

	-- TEAM CHECK
	if teamCheck and player.Team == LocalPlayer.Team then
		return
	end

	-- ALIVE CHECK
	if aliveCheck then
		local humanoid = character:FindFirstChildOfClass("Humanoid")
		if not humanoid or humanoid.Health <= 0 then
			return
		end
	end

	-- WALL CHECK
	if wallCheck then
		local part = character:FindFirstChild("Head") or character:FindFirstChild("HumanoidRootPart")
		if part and not isVisible(part) then
			return
		end
	end

	-- SHOOT
	VIM:SendMouseButtonEvent(0,0,0,true,game,0)
	task.wait(triggerDelay)
	VIM:SendMouseButtonEvent(0,0,0,false,game,0)

end)

--// TRIGGERBOT TOGGLE
MainTab:CreateToggle({
   Name = "Triggerbot",
   CurrentValue = false,
   Callback = function(Value)

		triggerEnabled = Value

		if Value then
			Indicator:Set("Status: ON")
		else
			Indicator:Set("Status: OFF")
		end

   end,
})

--// DELAY SLIDER
MainTab:CreateSlider({
   Name = "Trigger Delay",
   Range = {0,0.3},
   Increment = 0.01,
   CurrentValue = 0.05,
   Callback = function(Value)
		triggerDelay = Value
   end,
})

--// TEAM CHECK
MainTab:CreateToggle({
   Name = "Team Check",
   CurrentValue = false,
   Callback = function(Value)
		teamCheck = Value
   end,
})

--// ALIVE CHECK
MainTab:CreateToggle({
   Name = "Alive Check",
   CurrentValue = false,
   Callback = function(Value)
		aliveCheck = Value
   end,
})

--// WALL CHECK
MainTab:CreateToggle({
   Name = "Wall Check",
   CurrentValue = false,
   Callback = function(Value)
		wallCheck = Value
   end,
})

--// TRIGGERBOT KEYBIND
MainTab:CreateKeybind({
   Name = "Triggerbot Keybind",
   CurrentKeybind = "G",
   HoldToInteract = false,
   Callback = function()

		triggerEnabled = not triggerEnabled

		if triggerEnabled then
			Indicator:Set("Status: ON")
		else
			Indicator:Set("Status: OFF")
		end

   end,
})
