#![cfg_attr(target_arch = "wasm32", no_std)]

pub mod car;
pub mod game;
pub mod math;
pub mod track;

#[cfg(target_arch = "wasm32")]
mod wasm;
