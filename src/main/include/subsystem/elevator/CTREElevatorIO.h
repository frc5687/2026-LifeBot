// #pragma once

// #include <ctre/phoenix6/CANcoder.hpp>
// #include <ctre/phoenix6/TalonFX.hpp>
// #include <ctre/phoenix6/controls/MotionMagicVoltage.hpp>
// #include <units/length.h>

// #include "subsystem/elevator/ElevatorIO.h"
// #include "utils/CANDevice.h"

// class CTREElevatorIO final : public ElevatorIO {
//  public:
//   CTREElevatorIO(CANDevice leftMotor, CANDevice rightMotor,
//                  CANDevice leftEncoder, CANDevice rightEncoder);

//   void UpdateInputs(ElevatorIOInputs& inputs) override;
//   void SetHeight(units::meter_t height) override;
//   void Stop() override;
//   bool ZeroAtBottom() override;

//  private:
//   bool ConfigureHardware();

//   ctre::phoenix6::hardware::TalonFX m_leader;
//   ctre::phoenix6::hardware::TalonFX m_follower;
//   ctre::phoenix6::hardware::CANcoder m_leaderEncoder;
//   ctre::phoenix6::hardware::CANcoder m_followerEncoder;

//   ctre::phoenix6::controls::MotionMagicVoltage m_leaderMotionRequest{0_tr};
//   ctre::phoenix6::controls::MotionMagicVoltage m_followerMotionRequest{0_tr};

//   bool m_configured{false};
// };
#pragma once

#include "ElevatorIO.h"
#include "ctre/phoenix6/StatusSignal.hpp"
#include "ctre/phoenix6/TalonFX.hpp"
#include "ctre/phoenix6/controls/MotionMagicVoltage.hpp"
#include "ctre/phoenix6/controls/VoltageOut.hpp"
#include "ctre/phoenix6/core/CoreTalonFX.hpp"
#include "units/angle.h"
#include "units/angular_velocity.h"
#include "utils/CANDevice.h"

class CTREElevatorIO : public ElevatorIO {
 public:
  CTREElevatorIO(const CANDevice& leftMotor, const CANDevice& rightMotor);
  void UpdateInputs(ElevatorIOInputs& inputs) override;
  void SetHeight(units::meter_t desiredHeight) override;
  void SetVoltage(units::volt_t voltage) override;
  bool AtSetpoint();

 private:
  ctre::phoenix6::hardware::TalonFX m_leader;
  ctre::phoenix6::hardware::TalonFX m_follower;

  // Remember that CTRE singals are OWNED by the motor, so we just get a
  // reference to that signal
  ctre::phoenix6::StatusSignal<units::turn_t>& m_leaderPositionSignal;
  ctre::phoenix6::StatusSignal<units::turns_per_second_t>& m_leaderVelocitySignal;
  ctre::phoenix6::StatusSignal<units::ampere_t>& m_leaderCurrentSignal;

  ctre::phoenix6::StatusSignal<units::turn_t>& m_followerPositionSignal;
  ctre::phoenix6::StatusSignal<units::turns_per_second_t>&
      m_followerVelocitySignal;
  ctre::phoenix6::StatusSignal<units::ampere_t>& m_followerCurrentSignal;

  std::array<ctre::phoenix6::BaseStatusSignal*, 6> m_batchSignals;

  // ctre::phoenix6::controls::PositionVoltage m_leaderController;
  // ctre::phoenix6::controls::PositionVoltage m_followerController;

  ctre::phoenix6::controls::MotionMagicVoltage m_leaderController;
  ctre::phoenix6::controls::MotionMagicVoltage m_followerController;

  ctre::phoenix6::controls::VoltageOut m_leaderVoltage;
  ctre::phoenix6::controls::VoltageOut m_followerVoltage;

  ctre::phoenix6::configs::TalonFXConfiguration m_leaderConfig{};
  ctre::phoenix6::configs::TalonFXConfiguration m_followerConfig{};
};
