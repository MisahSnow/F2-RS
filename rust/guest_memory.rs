//! Guest addresses follow the mapping used by the ReXGlue load/store macros.

#[inline]
pub(crate) fn host_offset(address: u32) -> usize {
    let offset = if cfg!(windows) && address >= 0xE000_0000 {
        0x1000
    } else {
        0
    };
    address as usize + offset
}

#[cfg(test)]
mod tests {
    use super::host_offset;

    #[test]
    fn maps_the_windows_physical_alias_at_its_boundary() {
        let bias = if cfg!(windows) { 0x1000 } else { 0 };
        assert_eq!(host_offset(0xDFFF_FFFF), 0xDFFF_FFFF);
        assert_eq!(host_offset(0xE000_0000), 0xE000_0000 + bias);
        assert_eq!(host_offset(0xFFFF_FFFF), 0xFFFF_FFFF + bias);
    }
}
