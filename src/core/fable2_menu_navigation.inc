R"lua(
local function installMenuNavigation(contract, fast, useRust, perFrame, alignPrompt)
  local formatter = g_MenuFormatter
  if formatter.f2NavigationImplementation then return end

  -- The original methods remain callable with rust_menu_navigation disabled.
  -- Rust owns numeric state transitions. The presentation owns its elements,
  -- ordered Lua tables, and completion callbacks.
  local native = useRust and type(__f2_menu_navigation) == "function" and __f2_menu_navigation
  if type(GUI) ~= "table" or type(GUI.CanNavigate) ~= "function" or
     type(GUI.DoNavigate) ~= "function" or type(GUI.UpdateInput) ~= "function" or
     type(formatter.ProcessAnimationList) ~= "function" or
     type(formatter.UpdateAnimations) ~= "function" then
    native = nil
  end
  local duration, first, subsequent = 0.06, 0.20, 0.105
  if native then
    local speed, initial, repeatDelay = native(0)
    if speed then
      duration, first, subsequent = speed, initial, repeatDelay
    else
      native = nil
    end
  end
  formatter.f2NavigationImplementation = native and "rust" or "lua"
  local armAnimations
  local scrollDuration
  if native then
    local function canNavigate()
      local timing = GUI.Timing
      return native(1, timing.TimeSinceLastNavigate, timing.NavigateInterval) == 1
    end
    local function doNavigate()
      local timing, input = GUI.Timing, GUI.Input
      timing.TimeSinceLastNavigate, input.NavigationCount, timing.NavigateInterval =
        native(2, input.NavigationCount, timing.NavigateInterval, timing.SUBSEQUENT_NAVIGATE_INTERVAL)
    end
    local function updateInput()
      local timing, input, state = GUI.Timing, GUI.Input, GUI.State
      if not input or not timing then return end
      local held = input.PushingUpHeld or input.PushingDownHeld or
                   input.PushingLeftHeld or input.PushingRightHeld
      timing.TimeSinceLastNavigate, input.NavigationCount, timing.NavigateInterval =
        native(3, timing.TimeSinceLastNavigate, timing.INPUT_INTERVAL_CLAMP,
          state.TimeElapsed, state.LeftThumbStickX, state.LeftThumbStickY,
          input.THUMBSTICK_RELEASE_THRESHOLD, held and 1 or 0,
          input.NavigationCount, timing.NavigateInterval, timing.FIRST_NAVIGATE_INTERVAL)
    end
    GUI.CanNavigate, GUI.DoNavigate, GUI.UpdateInput = canNavigate, doNavigate, updateInput

    function formatter:ProcessAnimationList()
      local now = getElapsedTime()
      local consumed = 0
      for _, set in ipairs(g_AnimationList) do
        local action = native(4, now, set.start_time, set.time_delay)
        if action == 0 then return end
        if action == 1 then
          set.start_time = now
          self:StartAnimations(set)
          break
        end
        if action == 3 then self:StartAnimations(set) end
        consumed = consumed + 1
      end
      for index = consumed, 1, -1 do table.remove(g_AnimationList, index) end
    end

    if perFrame and fast then
      scrollDuration = native(12)
      local startAnimations = formatter.StartAnimations
      local function startScrollProperty(self, element, animation)
        local property = animation.property
        local target, field = element, property
        if property == "titletextsize" or property == "titletexttruncate" then
          target = getElement("Icon.Title", element)
          field = property == "titletextsize" and "size" or "truncate"
        end
        local tracks = g_AnimateTable.Animations[target]
        local previous
        for _, track in ipairs(tracks or {}) do
          if track.property == field then previous = track break end
        end
        self:AnimatePropertyTo(element, property, animation.end_val,
          scrollDuration, animation.callback_func)
        tracks = g_AnimateTable.Animations[target]
        local track = tracks and tracks[#tracks]
        if track and track ~= previous and track.property == field then
          track.scrollVelocity = previous and previous.frameVelocity or 0
        end
      end

      function formatter:StartAnimations(set)
        if not set.f2Scroll then return startAnimations(self, set) end
        for _, animation in pairs(set.animations) do
          if animation.duration == ANIMATE_TIME then
            startScrollProperty(self, set.element, animation)
          else
            self:AnimatePropertyTo(set.element, animation.property, animation.end_val,
              animation.duration, animation.callback_func)
          end
        end
      end
    end

    local function applySample(animation, value)
      local property = animation.property
      if property == "titletextsize" or property == "titletexttruncate" then
        local title = getElement("Icon.Title", animation.element)
        if title then
          if property == "titletextsize" then
            setAttribute(title, "size", value)
          elseif hasAttribute(title, "truncate") then
            setAttribute(title, "truncate", value)
          end
        end
      else
        setAttribute(animation.element, property, value)
      end
    end

    local function updateAnimations(frame)
      local now, fraction
      if frame then
        now, fraction = native(7)
      else
        now = getElapsedTime()
      end
      -- The regular update publishes the final transform to the draw queue.
      -- Keep the last interpolation sample on supplemental updates so the
      -- regular update still sees a changed value when it writes the target.
      local publishEnd = not frame or native(11) ~= 1
      local finished = {}
      for element, animations in pairs(g_AnimateTable.Animations) do
        local completed
        for index, animation in ipairs(animations) do
          local value, done
          if frame and animation.frameStart then
            if animation.scrollVelocity then
              value, done, animation.frameVelocity = native(12, now, fraction,
                animation.frameStart, animation.frameFraction, animation.duration,
                animation.start_val, animation.end_val, animation.scrollVelocity)
            else
              value, done = native(10, now, fraction, animation.frameStart, animation.frameFraction,
                animation.duration, animation.start_val, animation.end_val)
            end
          elseif not frame then
            value, done = native(5, now, animation.start_time, animation.duration,
              animation.start_val, animation.end_val)
          end
          if value and (publishEnd or value ~= animation.end_val) then
            applySample(animation, value)
          end
          if done == 1 and publishEnd then
            if not completed then
              completed = {}
              finished[element] = completed
            end
            if animation.scrollVelocity then
              completed[index] = animation
            else
              -- Authored animations retire only the last completed track per element.
              completed.legacy = index
            end
          end
        end
      end
      for element, completed in pairs(finished) do
        local tracks = g_AnimateTable.Animations[element]
        for index = #tracks, 1, -1 do
          local animation = tracks[index]
          if animation and (completed.legacy == index or completed[index] == animation) then
            if animation.callback_func then animation:callback_func(animation) end
            tracks = g_AnimateTable.Animations[element]
            table.remove(tracks, index)
          end
        end
      end
    end

    if perFrame then
      local visible = true
      local bound = false
      function formatter:f2RenderFrame()
        updateAnimations(true)
        alignPrompt()
      end
      local function unbind()
        if bound then native(9) end
        bound = false
      end
      pcall(registerForEvent, "OnEnter", contract, function() visible = true end)
      pcall(registerForEvent, "OnExit", contract, function()
        visible = false
        unbind()
      end)
      armAnimations = function()
        if not visible then return false end
        local now, fraction
        for _, animations in pairs(g_AnimateTable.Animations) do
          for _, animation in ipairs(animations) do
            if not now then now, fraction = native(7) end
            if not animation.frameStart then
              animation.frameStart, animation.frameFraction = now, fraction
            end
          end
        end
        if now then
          bound = native(8) == 1
        else
          unbind()
        end
        return bound
      end
    end

    function formatter:UpdateAnimations()
      local atFrameRate = armAnimations and armAnimations()
      -- Sample inside GameFace's update so the new properties are included
      -- when it publishes the geometry. Finish rows in the same update.
      if atFrameRate then
        self:f2RenderFrame()
      else
        updateAnimations(false)
      end
    end
  end

  if not fast then return end
  local function tuneNavigation()
    ANIMATE_TIME = duration
    if type(GUI) == "table" and type(GUI.Timing) == "table" then
      GUI.Timing.FIRST_NAVIGATE_INTERVAL = first
      GUI.Timing.SUBSEQUENT_NAVIGATE_INTERVAL = subsequent
    end
  end
  tuneNavigation()
  pcall(registerForEvent, "OnEnter", contract, tuneNavigation)

  if type(formatter.onScrollUp) ~= "function" or type(formatter.onScrollDown) ~= "function" then
    return
  end
  local function scrollNow(original)
    return function(self, ...)
      local pending = #g_AnimationList
      original(self, ...)
      if scrollDuration and not (...) then
        for index = pending + 1, #g_AnimationList do
          local set = g_AnimationList[index]
          if set.time_delay <= 0 then set.f2Scroll = true end
        end
      end
      if pending ~= 0 or #g_AnimationList == 0 then return end
      local elements = {}
      for _, set in ipairs(g_AnimationList) do
        if set.time_delay > 0 then return end
        elements[set.element] = true
      end
      self:ProcessAnimationList()
      if armAnimations and armAnimations() then return end
      for element in pairs(elements) do
        for _, animation in ipairs(g_AnimateTable.Animations[element] or {}) do
          if (animation.property == "position.x" or animation.property == "position.y")
              and animation.duration > 0 then
            local started, value
            if native then
              started, value = native(6, animation.start_time, animation.duration,
                animation.start_val, animation.end_val)
            else
              local elapsed = math.min(animation.duration, 1 / 120)
              local progress = elapsed / animation.duration
              started = animation.start_time - elapsed
              value = animation.start_val + (animation.end_val - animation.start_val) * progress
            end
            animation.start_time = started
            setAttribute(element, animation.property, value)
          end
        end
      end
    end
  end
  formatter.onScrollUp = scrollNow(formatter.onScrollUp)
  formatter.onScrollDown = scrollNow(formatter.onScrollDown)
end
)lua"
