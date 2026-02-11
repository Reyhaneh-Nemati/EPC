from epc_simulator import EPCSimulator
import numpy as np

def run_test_suite():
    print("Starting EPC Software Simulation (Matching Hardware Logic)")
    print("="*60)
    
    # High Dimension Sphere Test - Increased iterations and population for convergence
    sphere_cfg = {
        'pop_size': 50,
        'dimensions': 50,
        'max_iter': 1000,
        'func_type': 0, # Sphere
        'bound_low': -100.0,
        'bound_high': 100.0,
        'target_err': 1e-4
    }
    
    print("\n[TEST 1] High-Dim Sphere (D=50)")
    sim_sphere = EPCSimulator(sphere_cfg)
    best_cost, _ = sim_sphere.run()
    print(f"Final Result: {best_cost:.10f}")
    
    # Rosenbrock Test
    rosen_cfg = {
        'pop_size': 50,
        'dimensions': 10,
        'max_iter': 2000,
        'func_type': 1, # Rosenbrock
        'bound_low': -5.0,
        'bound_high': 5.0,
        'target_err': 1e-3
    }
    
    print("\n[TEST 2] Rosenbrock (D=10)")
    sim_rosen = EPCSimulator(rosen_cfg)
    best_cost_r, _ = sim_rosen.run()
    print(f"Final Result: {best_cost_r:.10f}")

if __name__ == "__main__":
    run_test_suite()