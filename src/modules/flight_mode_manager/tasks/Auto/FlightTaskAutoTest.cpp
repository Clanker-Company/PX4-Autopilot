/****************************************************************************
 *
 *   Copyright (c) 2018-2026 PX4 Development Team. All rights reserved.
 *
 * Redistribution and use in source and binary forms, with or without
 * modification, are permitted provided that the following conditions
 * are met:
 *
 * 1. Redistributions of source code must retain the above copyright
 *    notice, this list of conditions and the following disclaimer.
 * 2. Redistributions in binary form must reproduce the above copyright
 *    notice, this list of conditions and the following disclaimer in
 *    the documentation and/or other materials provided with the
 *    distribution.
 * 3. Neither the name PX4 nor the names of its contributors may be
 *    used to endorse or promote products derived from this software
 *    without specific prior written permission.
 *
 * THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
 * "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
 * LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS
 * FOR A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE
 * COPYRIGHT OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT,
 * INCIDENTAL, SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING,
 * BUT NOT LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS
 * OF USE, DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED
 * AND ON ANY THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT
 * LIABILITY, OR TORT (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN
 * ANY WAY OUT OF THE USE OF THIS SOFTWARE, EVEN IF ADVISED OF THE
 * POSSIBILITY OF SUCH DAMAGE.
 *
 ****************************************************************************/

#include <gtest/gtest.h>
#include "FlightTaskAuto.hpp"

namespace
{
class TestableAuto : public FlightTaskAuto
{
public:
	using FlightTask::_acceleration;
	using FlightTask::_position;
	using FlightTask::_velocity;
	using FlightTaskAuto::_position_smoothing;
};
}

TEST(FlightTaskAutoTest, UnknownSetpointIgnoresMeasuredAcceleration)
{
	TestableAuto task;
	task._position = matrix::Vector3f(1.f, 2.f, -3.f);
	task._velocity = matrix::Vector3f(.1f, -.2f, .3f);
	task._acceleration = matrix::Vector3f(4.f, 0.f, 0.f);

	ASSERT_TRUE(task.activate(FlightTask::empty_trajectory_setpoint));
	EXPECT_EQ(task._position_smoothing.getCurrentAcceleration(), matrix::Vector3f(0.f, 0.f, 0.f));
	EXPECT_EQ(task._position_smoothing.getCurrentVelocity(), task._velocity);
	EXPECT_EQ(task._position_smoothing.getCurrentPosition(), task._position);
}

TEST(FlightTaskAutoTest, KeepsFiniteComponents)
{
	TestableAuto task;
	task._acceleration = matrix::Vector3f(0.f, 4.f, -4.f);
	auto last = FlightTask::empty_trajectory_setpoint;
	last.acceleration[0] = -1.5f;
	last.acceleration[1] = INFINITY;
	last.acceleration[2] = .5f;

	ASSERT_TRUE(task.activate(last));
	EXPECT_EQ(task._position_smoothing.getCurrentAcceleration(), matrix::Vector3f(-1.5f, 0.f, .5f));
}
