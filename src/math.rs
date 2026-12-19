pub use core::f32::consts::{PI, TAU};

pub fn clamp(value: f32, minimum: f32, maximum: f32) -> f32 {
    if value < minimum {
        minimum
    } else if value > maximum {
        maximum
    } else {
        value
    }
}

pub fn abs(value: f32) -> f32 {
    if value < 0.0 {
        -value
    } else {
        value
    }
}

pub fn sqrt(value: f32) -> f32 {
    if value <= 0.0 {
        return 0.0;
    }
    let mut estimate = if value > 1.0 { value } else { 1.0 };
    for _ in 0..16 {
        estimate = 0.5 * (estimate + value / estimate);
    }
    estimate
}

pub fn sin(angle: f32) -> f32 {
    let mut x = angle % TAU;
    if x > PI {
        x -= TAU;
    } else if x < -PI {
        x += TAU;
    }
    let x2 = x * x;
    let x4 = x2 * x2;
    let x6 = x4 * x2;
    let x8 = x4 * x4;
    let x10 = x8 * x2;
    x * (1.0 - x2 / 6.0 + x4 / 120.0 - x6 / 5_040.0 + x8 / 362_880.0 - x10 / 39_916_800.0)
}

pub fn cos(angle: f32) -> f32 {
    sin(angle + PI / 2.0)
}

fn atan_unit(value: f32) -> f32 {
    let value2 = value * value;
    let value4 = value2 * value2;
    let value6 = value4 * value2;
    let value8 = value4 * value4;
    let value10 = value8 * value2;
    let value12 = value10 * value2;
    let value14 = value12 * value2;
    value
        * (1.0 - value2 / 3.0 + value4 / 5.0 - value6 / 7.0 + value8 / 9.0 - value10 / 11.0
            + value12 / 13.0
            - value14 / 15.0)
}

pub fn atan(value: f32) -> f32 {
    if value == 0.0 {
        return 0.0;
    }
    let sign = if value < 0.0 { -1.0 } else { 1.0 };
    let magnitude = abs(value);
    if magnitude > 1.0 {
        sign * (PI / 2.0 - atan_unit(1.0 / magnitude))
    } else if magnitude > 0.414_213_56 {
        sign * (PI / 4.0 + atan_unit((magnitude - 1.0) / (magnitude + 1.0)))
    } else {
        sign * atan_unit(magnitude)
    }
}

pub fn atan2(y: f32, x: f32) -> f32 {
    if x > 0.0 {
        atan(y / x)
    } else if x < 0.0 && y >= 0.0 {
        atan(y / x) + PI
    } else if x < 0.0 {
        atan(y / x) - PI
    } else if y > 0.0 {
        PI / 2.0
    } else if y < 0.0 {
        -PI / 2.0
    } else {
        0.0
    }
}

pub fn normalize_angle(angle: f32) -> f32 {
    let mut result = angle % TAU;
    if result > PI {
        result -= TAU;
    } else if result < -PI {
        result += TAU;
    }
    result
}

#[cfg(test)]
mod tests {
    use super::*;

    #[test]
    fn trigonometry_handles_full_turns() {
        assert!(abs(sin(0.0)) < 0.0001);
        assert!(abs(cos(0.0) - 1.0) < 0.0001);
        assert!(abs(sin(PI / 2.0) - 1.0) < 0.0001);
        assert!(abs(cos(PI) + 1.0) < 0.0001);
        assert!(abs(sin(TAU * 3.0)) < 0.0001);
    }

    #[test]
    fn atan2_covers_all_quadrants() {
        assert!(abs(atan2(1.0, 1.0) - PI / 4.0) < 0.001);
        assert!(abs(atan2(1.0, -1.0) - 3.0 * PI / 4.0) < 0.001);
        assert!(abs(atan2(-1.0, -1.0) + 3.0 * PI / 4.0) < 0.001);
        assert!(abs(atan2(-1.0, 1.0) + PI / 4.0) < 0.001);
    }
}
