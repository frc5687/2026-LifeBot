#include "subsystem/elevator/CTREElevatorIO.h"

#include "ctre/phoenix6/StatusSignal.hpp"
#include "subsystem/elevator/ElevatorConstants.h"
#include "subsystem/elevator/ElevatorIO.h"
#include "units/velocity.h"
#include "units/voltage.h"
#include <iostream>

CTREElevatorIO::CTREElevatorIO(const CANDevice& leftMotor,
                               const CANDevice& rightMotor)
    : m_leader(leftMotor.id, leftMotor.bus),
      m_follower(rightMotor.id, rightMotor.bus),
      m_leaderPositionSignal(m_leader.GetPosition()),
      m_leaderVelocitySignal(m_leader.GetVelocity()),
      m_leaderCurrentSignal(m_leader.GetStatorCurrent()),
      m_followerPositionSignal(m_follower.GetPosition()),
      m_followerVelocitySignal(m_follower.GetVelocity()),
      m_followerCurrentSignal(m_follower.GetStatorCurrent()),
      m_batchSignals{&m_leaderPositionSignal,  &m_leaderVelocitySignal,
                     &m_leaderCurrentSignal,        &m_followerPositionSignal,
                     &m_followerVelocitySignal, &m_followerCurrentSignal},
      m_leaderController(0_tr),
      m_followerController(0_tr),
      m_leaderVoltage(0_V),
      m_followerVoltage(0_V) {
  m_leaderConfig.MotorOutput.Inverted =
      ElevatorConstants::kLeftMotorInverted
          ? ctre::phoenix6::signals::InvertedValue::Clockwise_Positive
          : ctre::phoenix6::signals::InvertedValue::CounterClockwise_Positive;

  m_followerConfig.MotorOutput.Inverted =
      ElevatorConstants::kRightMotorInverted
          ? ctre::phoenix6::signals::InvertedValue::Clockwise_Positive
          : ctre::phoenix6::signals::InvertedValue::CounterClockwise_Positive;

  m_leaderConfig.Voltage.PeakForwardVoltage = 12_V;
  m_leaderConfig.Voltage.PeakReverseVoltage = -12_V;

  m_followerConfig.Voltage.PeakForwardVoltage = 12_V;
  m_followerConfig.Voltage.PeakReverseVoltage = -12_V;

  m_leaderConfig.Slot0.kP = ElevatorConstants::kP;
  m_leaderConfig.Slot0.kI = ElevatorConstants::kI;
  m_leaderConfig.Slot0.kD = ElevatorConstants::kD;

  // m_followerConfig.Slot0.kP = ElevatorConstants::kP;
  // m_followerConfig.Slot0.kI = ElevatorConstants::kI;
  // m_followerConfig.Slot0.kD = ElevatorConstants::kD;


   
  ctre::phoenix6::controls::DynamicMotionMagicVoltage m_leaderConfig = 
  ctre::phoenix6::controls::DynamicMotionMagicVoltage{0_tr, ElevatorConstants::kMotionMagicMaxVelo, ElevatorConstants::kMotionMagicAccel}
                .WithJerk(10000_tr_per_s_cu);

                if 

  // m_leaderConfig.MotionMagic.MotionMagicCruiseVelocity =
  //     ElevatorConstants::kMaxVelocity / ElevatorConstants::kDrumRadius *
  //     ElevatorConstants::kGearRatio * 1_tr;
  // m_leaderConfig.MotionMagic.MotionMagicAcceleration =
  //     ElevatorConstants::kMaxAcceleration / ElevatorConstants::kDrumRadius *
  //     ElevatorConstants::kGearRatio * 1_tr;
  // m_leaderConfig.MotionMagic.MotionMagicJerk = 10000_tr_per_s_cu;

  // m_followerConfig.MotionMagic.MotionMagicCruiseVelocity =
  //     ElevatorConstants::kMaxVelocity / ElevatorConstants::kDrumRadius *
  //     ElevatorConstants::kGearRatio * 1_tr;
  // m_followerConfig.MotionMagic.MotionMagicAcceleration =
  //     ElevatorConstants::kMaxAcceleration / ElevatorConstants::kDrumRadius *
  //     ElevatorConstants::kGearRatio * 1_tr;
  // m_followerConfig.MotionMagic.MotionMagicJerk = 10000_tr_per_s_cu;

  m_leader.GetConfigurator().Apply(m_leaderConfig);
  m_follower.GetConfigurator().Apply(m_followerConfig);

  m_leader.SetPosition(0_tr);
  m_follower.SetPosition(0_tr);

  m_follower.SetControl(ctre::phoenix6::controls::Follower{leftMotor.id, true});
}

void CTREElevatorIO::UpdateInputs(ElevatorIOInputs& inputs) {
  ctre::phoenix6::BaseStatusSignal::RefreshAll(m_batchSignals);

  inputs.leftMotorPosition = m_leaderPositionSignal.GetValue();
  inputs.rightMotorPosition = m_followerPositionSignal.GetValue();

  units::meter_t leftPositionMeters = inputs.leftMotorPosition *
                                      ElevatorConstants::kCircumference /
                                      ElevatorConstants::kGearRatio / 1_tr;
  units::meter_t rightPositionMeters = inputs.rightMotorPosition *
                                       ElevatorConstants::kCircumference /
                                       ElevatorConstants::kGearRatio / 1_tr;

  inputs.elevatorHeight = (leftPositionMeters + rightPositionMeters) / 2.0;

  inputs.leftMotorVelocity = m_leaderVelocitySignal.GetValue();
  inputs.rightMotorVelocity = m_followerVelocitySignal.GetValue();

  units::meters_per_second_t leftVelocity =
      inputs.leftMotorVelocity * ElevatorConstants::kCircumference /
      ElevatorConstants::kGearRatio / 1_tr;
  units::meters_per_second_t rightVelocity =
      inputs.rightMotorVelocity * ElevatorConstants::kCircumference /
      ElevatorConstants::kGearRatio / 1_tr;

  inputs.elevatorVelocity = (leftVelocity + rightVelocity) / 2.0;

  // inputs.timestamp = frc::Timer::GetFPGATimestamp();
}

void CTREElevatorIO::SetHeight(units::meter_t desiredHeight) {
  units::turn_t leftMotorTurns = desiredHeight /
                                 ElevatorConstants::kCircumference *
                                 ElevatorConstants::kGearRatio * 1_tr;
  // units::turn_t rightMotorTurns = desiredHeight /
  //                                 ElevatorConstants::kCircumference *
  //                                 ElevatorConstants::kGearRatio * 1_tr;

  m_leader.SetControl(m_leaderController.WithPosition(leftMotorTurns));
}

void CTREElevatorIO::SetVoltage(units::volt_t voltage) {
  m_leader.SetControl(m_leaderVoltage.WithOutput(voltage));
}


bool CTREElevatorIO::AtSetpoint(){
 if(m_leaderPositionSignal.GetValue() *
    ElevatorConstants::kCircumference /
    ElevatorConstants::kGearRatio / 1_tr;
    + m_followerPositionSignal.GetValue()*
    ElevatorConstants::kCircumference /
    ElevatorConstants::kGearRatio / 1_tr / 2
     < ElevatorConstants::kPositionTolorance){
  return true;
 }
 else{
  return false;
 }
}