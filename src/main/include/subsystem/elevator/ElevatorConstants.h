#pragma once

#include "subsystem/elevator/ElevatorSubsystem.h"
#include "units/mass.h"
#include <numbers>

#include <units/length.h>
#include <frc/system/plant/DCMotor.h>

namespace ElevatorConstants {


inline constexpr double kGearRatio = 4.0;  // TODO: enter actual ratio

inline constexpr frc::DCMotor kMotor = frc::DCMotor::KrakenX60(2);

inline constexpr units::meter_t kDrumRadius = 0.0215_m;  // TODO: measure it
inline constexpr auto kCircumference =
    2.0 * std::numbers::pi_v<double> * kDrumRadius;

inline constexpr units::kilogram_t kMass = 2.5_kg;

inline constexpr units::meter_t kMaxHeight = 1.23_m;
inline constexpr units::meter_t kMinHeight = 0.0_m;
inline constexpr units::meter_t kPositionTolorance = 0.01_m;

// -------------------- Motor / sensor directions --------------------
// Verify each direction with the elevator safely supported and motor output
// disabled. These are independent because the two sides may be mirror-mounted.
inline constexpr bool kLeftMotorInverted = false;   // TODO: verify
inline constexpr bool kRightMotorInverted = true;  // TODO: verify
inline constexpr bool kLeftEncoderCounterClockwisePositive = true;   // TODO
inline constexpr bool kRightEncoderCounterClockwisePositive = true;  // TODO

// -------------------- Motion Magic / PID --------------------
// Talon FX position units are mechanism rotations after applying the ratio above.
// Start with conservative values and tune under your team's controls lead.
inline constexpr double kP = 5.00;  // TODO: tune
inline constexpr double kI = 0.00;  // Usually start at 0
inline constexpr double kD = 0.00;  // TODO: tune

// Mechanism rotations per second and mechanism rotations per second squared.
inline constexpr units::meters_per_second_t kMaxVelocity =
    (kMotor.freeSpeed / kGearRatio) * kDrumRadius / 1_rad;  // TODO: tune
inline constexpr units::meters_per_second_squared_t kMaxAcceleration = .5_mps_sq;



inline constexpr units::turns_per_second_t kMotionMagicMaxVelo =  ElevatorConstants::kMaxVelocity / ElevatorConstants::kDrumRadius *
      ElevatorConstants::kGearRatio * 1_tr;
    
    
inline constexpr units::turns_per_second_squared_t kMotionMagicAccel = ElevatorConstants::kMaxAcceleration / ElevatorConstants::kDrumRadius *
      ElevatorConstants::kGearRatio * 1_tr;

}  // namespace ElevatorConstants
