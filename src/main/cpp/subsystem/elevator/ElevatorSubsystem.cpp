#include "subsystem/elevator/ElevatorSubsystem.h"

#include <utility>

#include "subsystem/elevator/ElevatorConstants.h"
#include <iostream>

ElevatorSubsystem::ElevatorSubsystem(std::unique_ptr<ElevatorIO> io)
    : LoggedSubsystem("Elevator"), m_io{std::move(io)} {}

void ElevatorSubsystem::SetElevatorHeight(units::meter_t height) {
  m_desiredPostion = height;
  m_io->SetHeight(m_desiredPostion);
}

void ElevatorSubsystem::SetVoltage(units::volt_t voltage){
    m_io ->SetVoltage(voltage);
}

bool ElevatorSubsystem::AtSetpoint(){
  if ( m_desiredPostion - m_inputs.elevatorHeight < ElevatorConstants::kPositionTolorance){
      return true;}
  else{
    return false;
  }
}

void ElevatorSubsystem::UpdateInputs() {
  m_io->UpdateInputs(m_inputs);
}

void ElevatorSubsystem::LogTelemetry() {
  Log("ElevatorHeight", m_inputs.elevatorHeight.value());
  Log("ElevatorVelocity", m_inputs.elevatorVelocity.value());
  Log("ElevatorDesiredHeight", m_desiredPostion.value());
}
