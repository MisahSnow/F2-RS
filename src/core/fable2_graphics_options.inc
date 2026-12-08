R"lua(
local function installGraphicsOptions(contract, menu, formatter)
  local native = __f2_menu_navigation
  if type(native) ~= "function" or not menu or not formatter or menu.f2GraphicsOptions then return end
  local activeWidth, activeHeight = native(13)
  if not activeWidth then return end
  menu.f2GraphicsOptions = true

  local offOn = {{0, "Off"}, {1, "On"}}
  local displays = {{0, "Automatic"}}
  for i, name in ipairs(f2DisplayNames) do
    local label = "Display " .. i
    if name ~= "" then label = label .. " (" .. name .. ")" end
    displays[#displays + 1] = {i, label}
  end
  local displaySettings = {
    {1, "Gameplay Frame Limit", "Frame Limit", {{30, "30 FPS"}, {60, "60 FPS"}, {80, "80 FPS"},
        {120, "120 FPS"}, {0, "Unlimited"}}},
    {2, "Display Mode", "Mode", {{1, "Fullscreen"}, {0, "Windowed"}}},
    {3, "Monitor", "Monitor", displays},
    {4, "VSync", "VSync", offOn},
    {5, "Aspect Ratio", "Aspect", {{1, "Fit to Display"}, {0, "Original"}}},
  }
  local qualitySettings = {
    {6, "Anti-Aliasing", "MSAA", {{1, "Original 2x MSAA"}, {0, "Off"}}},
    {7, "FXAA", "FXAA", offOn},
    {8, "Texture Filtering", "Filtering", {{-1, "Game Default"}, {3, "4x"}, {4, "8x"}, {5, "16x"}}},
    {9, "Motion Blur", "Blur", {{1, "Original"}, {0, "Off"}}},
    {10, "Shadow Softness", "Shadows", {{0, "Sharp"}, {1, "Original"}, {2, "Soft"}}},
  }
  local presets = {
    {0, 0}, {1280, 720}, {1920, 1080}, {2560, 1080},
    {2560, 1440}, {3440, 1440}, {3840, 2160},
  }
  local pages, graphics, graphicsRoot, icon = {}, nil, nil, nil
  local visible = true

  local stockText = formatter.UpdateTextTag
  function formatter:UpdateTextTag(item, component)
    if item.f2GraphicsLabel then
      setAttribute(getElement("Icon.Title", component.element), "TextID", item.f2GraphicsLabel)
    else
      stockText(self, item, component)
    end
  end

  local function addRow(label, action)
    local root = menu.MenuRoot
    local item = menu:CreateMenuItem("F2GraphicsRow" .. #root.ChildItems, label, icon)
    item.f2GraphicsLabel, item.f2GraphicsAction = label, action
    item.ParentItem = root
    root.ChildItems[#root.ChildItems + 1] = item
    return item
  end

  local function activeItem()
    return menu.VisibleInfo and menu.VisibleInfo.VisibleElements[menu.CurrentHighlightIdx]
  end

  local function refreshPage()
    local page = pages[#pages]
    local root = menu.MenuRoot
    root.ChildItems = {}
    menu.SpawnedItems = {}
    menu.NumberOfItems = 0
    local initial = page.draw() or 1
    formatter:forceReset(math.min(page.index or initial, #root.ChildItems))
    menu:DirtyHighlight()
  end

  local function openPage(draw)
    if #pages > 0 then
      pages[#pages].index = menu.CurrentHighlightIdx
    else
      menu:PushMenuState()
      graphicsRoot = menu.MenuRoot
    end
    pages[#pages + 1] = {draw = draw}
    refreshPage()
  end

  local function closePage()
    table.remove(pages)
    if #pages > 0 then
      refreshPage()
    else
      graphicsRoot = nil
      menu:PopMenuState()
    end
  end

  local function refreshLabels(drawLabels)
    drawLabels()
    for _, component in pairs(formatter.MenuItems) do
      local item = component.MenuItemRef
      if item and item.f2GraphicsLabel then formatter:UpdateTextTag(item, component) end
    end
  end

  local function openChoices(setting, begin)
    local id, label, prefix, choices = unpack(setting)
    local current = native(16, id)
    local pageSize = #choices > 7 and 5 or 7
    local turning = begin ~= nil
    if not turning then
      begin = 1
      for i, choice in ipairs(choices) do
        if choice[1] == current then begin = math.floor((i - 1) / pageSize) * pageSize + 1 end
      end
    end
    local function draw()
      local rows, failure = {}, nil
      local function update()
        local requested, active, restart = native(16, id)
        for _, record in ipairs(rows) do
          local item, value, name = unpack(record)
          local text = prefix .. ": " .. name
          if item == failure then
            text = "Could not save " .. label
          elseif value == requested and restart == 1 then
            text = name .. " (Restart to apply)"
          elseif value == active then
            text = name .. " (Current)"
          end
          item.f2GraphicsLabel = text
        end
      end
      local initial = 1
      for i = begin, math.min(begin + pageSize - 1, #choices) do
        local value, name = unpack(choices[i])
        local item
        item = addRow(name, function()
          failure = native(17, id, value) ~= 1 and item or nil
          refreshLabels(update)
        end)
        rows[#rows + 1] = {item, value, name}
        if value == current then initial = #rows end
      end
      local function turn(nextStart)
        openChoices(setting, nextStart)
      end
      if begin > 1 then addRow("Previous Displays", function() turn(begin - pageSize) end) end
      if begin + pageSize <= #choices then
        addRow("More Displays", function() turn(begin + pageSize) end)
      end
      update()
      return initial
    end
    if turning then
      pages[#pages] = {draw = draw}
      refreshPage()
    else
      openPage(draw)
    end
  end

  local function openSettings(settings)
    openPage(function()
      for _, setting in ipairs(settings) do
        local text = setting[2]
        local value, _, restart = native(16, setting[1])
        for _, choice in ipairs(setting[4]) do
          if value == choice[1] and #choice[2] <= 13 then
            text = setting[3] .. ": " .. choice[2]
            break
          end
        end
        if restart == 1 then text = setting[2] .. " (Restart)" end
        addRow(text, function() openChoices(setting) end)
      end
    end)
  end

  local function openResolution()
    openPage(function()
      local rows, failure = {}, nil
      local function update()
        local requestedWidth, requestedHeight = native(13, 1)
        for _, row in ipairs(rows) do
          local item, width, height, name = unpack(row)
          local text = name
          if item == failure then
            text = "Could not save resolution"
          elseif width == activeWidth and height == activeHeight then
            text = name .. " (Current)"
          elseif width == requestedWidth and height == requestedHeight then
            text = name .. " (Restart to apply)"
          end
          item.f2GraphicsLabel = text
        end
      end
      local function add(width, height)
        if #rows == 7 then return end
        for _, row in ipairs(rows) do
          if width == row[2] and height == row[3] then return end
        end
        local name = width == 0 and "Original" or string.format("%d x %d", width, height)
        local item
        item = addRow(name, function()
          failure = native(14, width, height) ~= 1 and item or nil
          refreshLabels(update)
        end)
        rows[#rows + 1] = {item, width, height, name}
      end
      add(native(13, 1))
      add(activeWidth, activeHeight)
      for _, size in ipairs(presets) do add(size[1], size[2]) end
      update()
    end)
  end

  local function openGraphics()
    openPage(function()
      addRow("Resolution", openResolution)
      addRow("Display", function() openSettings(displaySettings) end)
      addRow("Image Quality", function() openSettings(qualitySettings) end)
    end)
  end

  local function populate()
    if #pages > 0 then return true end
    local root = menu.MenuRoot
    local first = root and root.ChildItems[1]
    if not first or first.Name ~= "Game" then return false end
    if graphics and root.ChildItems[#root.ChildItems] == graphics then return true end
    icon = first.IconTexture
    graphics = menu:CreateMenuItem("F2Graphics", "Graphics", icon)
    graphics.f2GraphicsAction = openGraphics
    menu:AddChild(graphics)
    return true
  end

  registerForEvent("OnEnter", contract, function()
    visible = true
    if #pages > 0 and menu.MenuRoot ~= graphicsRoot then
      pages, graphicsRoot = {}, nil
      menu.Backup = nil
    end
  end)
  registerForEvent("OnExit", contract, function()
    visible = false
    if #pages > 0 and menu.MenuRoot == graphicsRoot then menu:PopMenuState() end
    pages, graphicsRoot = {}, nil
    native(15, 0)
  end)

  return function()
    if not visible or not populate() then return end
    local item = activeItem()
    local confirm, back = native(15, #pages > 0 and 2 or (item == graphics and 1 or 0))
    if back == 1 and #pages > 0 then
      closePage()
    elseif confirm == 1 and item and item.f2GraphicsAction then
      item.f2GraphicsAction()
    end
    if back == 1 or confirm == 1 then
      native(15, #pages > 0 and 2 or (activeItem() == graphics and 1 or 0))
    end
  end
end
)lua"
