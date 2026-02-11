import numpy as np
import random
from epc_math import (
    calculate_fitness, 
    calculate_distance, 
    calculate_heat_attraction, 
    update_spiral_position
)

class EPCSimulator:
    def __init__(self, config):
        self.n = config.get('pop_size', 20)
        self.dim = config.get('dimensions', 10)
        self.max_iter = config.get('max_iter', 100)
        self.func_type = config.get('func_type', 0)
        self.b_low = config.get('bound_low', -10.0)
        self.b_high = config.get('bound_high', 10.0)
        self.target = config.get('target_err', 1e-6)
        
        self.b = 0.5
        self.mu_start = 0.05
        self.mut_start = 0.05
        
        # Slower decay for Rosenbrock to allow it to "crawl" the valley
        if self.func_type == 1:
            self.mu_decay = 0.992
            self.mut_decay = 0.995 
        else:
            self.mu_decay = 0.99
            self.mut_decay = 0.98
        
        self.population = np.random.uniform(self.b_low, self.b_high, (self.n, self.dim))
        self.costs = np.array([calculate_fitness(p, self.func_type) for p in self.population])
        
        best_idx = np.argmin(self.costs)
        self.global_best_pos = self.population[best_idx].copy()
        self.global_best_cost = self.costs[best_idx]
        
    def run(self):
        current_mu = self.mu_start
        current_mut = self.mut_start
        stagnation_counter = 0
        
        range_span = self.b_high - self.b_low

        for iter_count in range(self.max_iter):
            # Sort population by fitness to allow "following" behavior
            sorted_indices = np.argsort(self.costs)
            self.population = self.population[sorted_indices]
            self.costs = self.costs[sorted_indices]
            
            # Simple Stagnation: Just slightly boost mutation if stuck
            if stagnation_counter > 40:
                current_mut = min(0.1, current_mut * 1.5)
                stagnation_counter = 0

            new_population = np.zeros_like(self.population)
            new_population[0] = self.global_best_pos.copy() 
            
            for i in range(1, self.n):
                # TARGET SHIFTING: Penguins follow either the global best or the one just better than them
                # This creates the "chain" effect that works for Rosenbrock
                target_idx = 0 if (random.random() > 0.3 or i == 1) else i - 1
                target_pos = self.population[target_idx]
                
                dist = calculate_distance(self.population[i], target_pos)
                Q = calculate_heat_attraction(dist, current_mu)
                
                updated_p = self.population[i].copy()
                dim_indices = list(range(self.dim))
                random.shuffle(dim_indices)
                
                for d in range(0, self.dim - 1, 2):
                    idx1, idx2 = dim_indices[d], dim_indices[d+1]
                    
                    v1, v2 = update_spiral_position(
                        self.population[i][idx1], self.population[i][idx2],
                        target_pos[idx1], target_pos[idx2],
                        Q, self.b
                    )
                    
                    # Mutation scaled by range
                    m_val = current_mut * np.random.uniform(-1, 1) * range_span
                    
                    # Small precision jitter for Rosenbrock
                    if self.func_type == 1:
                        m_val += np.random.normal(0, 0.01)

                    updated_p[idx1] = v1 + m_val
                    updated_p[idx2] = v2 + m_val
                
                if self.dim % 2 != 0:
                    idx = dim_indices[-1]
                    m_val = current_mut * np.random.uniform(-1, 1) * range_span
                    updated_p[idx] = target_pos[idx] + Q*(self.population[i][idx]-target_pos[idx]) + m_val
                
                updated_p = np.clip(updated_p, self.b_low, self.b_high)
                new_population[i] = updated_p
            
            self.population = new_population
            self.costs = np.array([calculate_fitness(p, self.func_type) for p in self.population])
            
            current_best_idx = np.argmin(self.costs)
            if self.costs[current_best_idx] < self.global_best_cost:
                self.global_best_cost = self.costs[current_best_idx]
                self.global_best_pos = self.population[current_best_idx].copy()
                stagnation_counter = 0
            else:
                stagnation_counter += 1
                
            if iter_count % 20 == 0:
                print(f"Iter {iter_count:4d} | Best: {self.global_best_cost:.6e} | Mu: {current_mu:.4f} | Mut: {current_mut:.4f}")

            if self.global_best_cost <= self.target:
                print(f"Goal Reached! Iter: {iter_count} Cost: {self.global_best_cost:.8f}")
                break
            
            # Decay parameters
            current_mu *= self.mu_decay
            current_mut *= self.mut_decay

        return self.global_best_cost, self.global_best_pos