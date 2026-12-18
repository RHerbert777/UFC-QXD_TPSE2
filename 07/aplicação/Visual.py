from vpython import *
import sys
import math

scene = canvas(title="Atitude da BBB - MPU6050", width=1000, height=700)
scene.background = vector(0.1, 0.1, 0.12)

# "chão" / referência
ground = box(pos=vector(0, -2, 0), size=vector(20, 0.1, 20), color=vector(0.2, 0.5, 0.2), opacity=0.4)

# avião simples feito de blocos
fus = box(pos=vector(0, 0, 0), size=vector(4, 0.35, 0.35), color=color.white)
wing = box(pos=vector(0, 0, 0), size=vector(1.2, 0.05, 5), color=color.blue)
tail_h = box(pos=vector(-1.6, 0.2, 0), size=vector(0.8, 0.05, 1.5), color=color.red)
tail_v = box(pos=vector(-1.8, 0.45, 0), size=vector(0.25, 0.7, 0.05), color=color.red)
nose = cone(pos=vector(2.0, 0, 0), axis=vector(0.8, 0, 0), radius=0.18, color=color.yellow)

plane = compound([fus, wing, tail_h, tail_v, nose])
plane.axis = vector(1, 0, 0)
plane.up = vector(0, 1, 0)

info = label(pos=vector(0, 3, 0), text="Aguardando dados...", box=False, height=18, color=color.white)

# filtro também no visualizador (opcional)
roll_f = 0.0
pitch_f = 0.0
beta = 0.15  # quanto menor, mais suave

def attitude_to_axis_up(roll_deg, pitch_deg):
    roll = math.radians(roll_deg)
    pitch = math.radians(pitch_deg)

    # eixo do nariz do avião
    forward = vector(math.cos(pitch), math.sin(pitch), 0)

    # vetor "para cima" básico antes do roll
    base_up = vector(-math.sin(pitch), math.cos(pitch), 0)

    # aplica roll ao redor do eixo longitudinal
    up = rotate(base_up, angle=roll, axis=forward)

    return forward, up

for line in sys.stdin:
    line = line.strip()
    if not line:
        continue

    parts = line.split()
    if len(parts) < 2:
        continue

    try:
        roll = float(parts[0])
        pitch = float(parts[1])
    except ValueError:
        continue

    # filtro visual
    roll_f = (1 - beta) * roll_f + beta * roll
    pitch_f = (1 - beta) * pitch_f + beta * pitch

    axis_vec, up_vec = attitude_to_axis_up(roll_f, pitch_f)

    plane.axis = axis_vec * 4.8
    plane.up = up_vec

    info.text = f"Roll: {roll_f:7.2f}°   Pitch: {pitch_f:7.2f}°"

    rate(60)