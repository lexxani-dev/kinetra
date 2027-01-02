// Copyright 2026 Daniel Dausend
// SPDX-License-Identifier: Apache-2.0

#pragma once

#include <cstdint>

namespace kinetra {

    /**
     * @brief Controls a brushed DC motor using two PWM signals.
     *
     * Supports bidirectional motor control, electrical braking
     * and gradual adjustment of the motor command.
     *
     * @note Designed for use with the Cytron MDD3A motor driver.
     */
    class Motor {

    public:
        /**
         * @brief Constructs a motor instance with the specified GPIO pins.
         *
         * @param pinA GPIO pin connected to motor driver input A.
         * @param pinB GPIO pin connected to motor driver input B.
         *
         * @note Hardware initialization is performed separately by init().
         */
        Motor(std::uint8_t pinA, std::uint8_t pinB)
            : pinA(pinA), pinB(pinB) {}

        /**
         * @brief Initializes both PWM channels and applies electrical braking.
         *
         * @return true if initialization succeeded, false otherwise.
         *
         * @note Both PWM duty cycles are initially set to zero.
         */
        bool init();

        /**
         * @brief Sets the target motor command.
         *
         * The sign determines the direction of rotation, while the
         * magnitude determines the target PWM duty cycle.
         *
         * @param command Signed motor command in the range [-1023, 1023].
         *
         * @pre The motor must be successfully initialized.
         * @note A command of zero requests a stop.
         */
        void setCommand(std::int16_t command);

        /**
         * @brief Immediately applies electrical braking.
         *
         * Resets the current and target motor commands to zero
         * and sets both PWM duty cycles to zero.
         *
         * @pre The motor must be successfully initialized.
         * @warning Electrical braking does not guarantee immediate
         *          mechanical standstill.
         */
        void stop();

        /**
         * @brief Gradually adjusts the current motor command
         *        towards the target motor command.
         *
         * Handles acceleration, deceleration and direction changes
         * without blocking the calling task.
         *
         * @pre The motor must be successfully initialized.
         * @note This method must be called periodically.
         */
        void update();

    private:
        static constexpr std::uint32_t PWM_FREQUENCY = 16000; // PWM frequency in Hz
        static constexpr std::uint8_t PWM_RESOLUTION = 10;    // PWM resolution in bits

        const std::uint8_t pinA;
        const std::uint8_t pinB;
    };

}