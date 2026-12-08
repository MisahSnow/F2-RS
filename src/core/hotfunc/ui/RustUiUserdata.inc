// Typed userdata creation and metatable validation.
UI_ENTRY(0x82BC6558, ProcessAndDispatchAndProcess_82BC6558, Create)
UI_ENTRY(0x82BC6CE8, sub_82BC6CE8, CheckType)
UI_ENTRY(0x82BB5BD0, sub_82BB5BD0, ReadTyped, UserdataKind::Vector, 0x82BB5BF4, 0x82BB5C14)
UI_ENTRY(0x82BB67C0, sub_82BB67C0, ReadTyped, UserdataKind::Color, 0x82BB67E4, 0x82BB6804)
UI_ENTRY(0x82BBB108, sub_82BBB108, ReadTyped, UserdataKind::Rotation, 0x82BBB12C, 0x82BBB14C)
UI_ENTRY(0x82BBC658, sub_82BBC658, ReadTyped, UserdataKind::Matrix, 0x82BBC67C, 0x82BBC69C)
UI_ENTRY(0x82BB5C30, ProcessAndDispatchAndProcess12_82BB5C30, CreateTyped, UserdataKind::Vector, 0x82BB5C50, 0x82BB5C68, 0x82BB5C74)
UI_ENTRY(0x82BB6820, ProcessAndHashAndProcess6_82BB6820, CreateTyped, UserdataKind::Color, 0x82BB6840, 0x82BB6858, 0x82BB6864)
UI_ENTRY(0x82BBB168, sub_82BBB168, CreateTyped, UserdataKind::Rotation, 0x82BBB188, 0x82BBB1A0, 0x82BBB1AC)
UI_ENTRY(0x82BD7DD8, ProcessAndDispatchAndProcess13_82BD7DD8, CreateTyped, UserdataKind::Handle, 0x82BD7DF8, 0x82BD7E18, 0x82BD7E24)

// Four-component colors.
UI_ENTRY(0x82BB5EB0, ProcessAndReadAndProcess4_82BB5EB0, ConstructColor)
UI_ENTRY(0x82BB6508, sub_82BB6508, CopyColor)
UI_ENTRY(0x82BB6590, sub_82BB6590, AssignColor)
UI_ENTRY(0x82BB66A8, sub_82BB66A8, CompareColor)
UI_ENTRY(0x82BB6768, sub_82BB6768, FormatColor)
UI_ENTRY(0x82BB6880, ProcessAndReadAndMask_82BB6880, ReadColorChannel)

UI_CALLEE(GetTypedField_822AF338, TypedField)
UI_CALLEE(ProcessAndHashString2_821E1408, ResolveField)
