use std::{ffi::OsStr, path::Path};

pub(crate) fn from_bytes(bytes: &[u8]) -> Option<&Path> {
    #[cfg(unix)]
    {
        use std::os::unix::ffi::OsStrExt;
        Some(Path::new(OsStr::from_bytes(bytes)))
    }
    #[cfg(windows)]
    {
        std::str::from_utf8(bytes).ok().map(OsStr::new).map(Path::new)
    }
}
