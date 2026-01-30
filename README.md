# OPD-TOKEN-allocator
Built Token Flow, a priority-based OPD scheduling engine that dynamically allocates patients to doctor time slots using queue prioritization, elastic capacity handling, and real-time reallocation for cancellations, no-shows, and emergencies.
TokenFlow – Priority-Based Healthcare Slot Allocator

Project Description:
TokenFlow is a system-design–oriented OPD scheduling engine that models how real hospitals allocate patient tokens across doctor time slots under strict capacity constraints and unpredictable real-world conditions.
The system manages multiple doctors operating in fixed time slots and assigns patients from different sources—walk-in, online booking, follow-up, paid priority, and emergency—using a priority-driven allocation algorithm. Each slot enforces hard capacity limits while still supporting elastic overrides for emergency cases.
When slots are full, patients are placed into a dynamically sorted waitlist based on priority. The engine continuously adapts to changes such as cancellations and no-shows by instantly reallocating freed slots to the highest-priority patient in the queue. This ensures optimal utilization of doctor time while maintaining fairness and urgency handling.
The project is implemented as an API-style service with clear data models for doctors, slots, tokens, and patients, along with a real-time dashboard to visualize system state. A full OPD-day simulation demonstrates how the system handles high patient load, prioritization, and dynamic reallocation in practice.
This project showcases strong system design principles, queue management, priority scheduling, edge-case handling, and real-world problem modeling relevant to scalable scheduling systems.
