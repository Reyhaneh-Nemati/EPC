import numpy as np

def calculate_fitness(position, func_type=0):
    if func_type == 0:
        return np.sum(np.square(position))
    else:
        return np.sum(100.0 * (position[1:] - position[:-1]**2.0)**2.0 + (1.0 - position[:-1])**2.0)

def calculate_distance(p1, p2):
    return np.linalg.norm(p1 - p2)

def calculate_heat_attraction(dist, mu):
    return np.exp(-mu * dist)

def update_spiral_position(dim1_val, dim2_val, target1, target2, Q, b=0.5):
    """
    Fixed Logic matching 'EPC_Unit.cpp' Hardware:
    1. Angles are calculated relative to origin (0,0).
    2. Theta interpolates between current angle and best angle based on Q.
    3. Radius is local distance scaled by soft braking.
    """
    # 1. Hardware logic: Calculate local distance for this specific pair
    dx = target1 - dim1_val
    dy = target2 - dim2_val
    dist_local = np.sqrt(dx**2 + dy**2)

    # 2. Hardware logic: Calculate angles relative to ORIGIN (0,0)
    theta_curr = np.arctan2(dim2_val, dim1_val)
    theta_best = np.arctan2(target2, target1)

    # 3. Hardware logic: Angle Interpolation
    # theta_new = theta_curr + Q * (theta_best - theta_curr)
    theta_new = theta_curr + Q * (theta_best - theta_curr)

    # 4. Hardware logic: Soft Braking Scale
    # Scale = 0.2 + 0.8 * (1 - Q)
    scale = 0.1 + 0.9 * (1.0 - Q) # Matches your update.cpp logic (0.1/0.9)

    # 5. Hardware logic: Spiral Calculation
    # radius = local_dist * scale
    r_k = dist_local * scale
    
    # spiral_x = r * cos(theta_new + b)
    spiral_x = r_k * np.cos(theta_new + b)
    spiral_y = r_k * np.sin(theta_new + b)

    # 6. Hardware logic: Final Position
    # new_x = x_best - spiral_x (Mutation added outside this function)
    new_dim1 = target1 - spiral_x
    new_dim2 = target2 - spiral_y
    
    return new_dim1, new_dim2