"""PyDoom — миниатюрный DOOM-подобный шутер на собственном raycasting-движке.

Управление: W/S — вперёд/назад, A/D — стрейф, Q/E или стрелки — поворот,
мышь — обзор, ЛКМ или Space — выстрел, R — рестарт, Esc — выход.
Зависимости: pygame (pip install pygame).
"""

import math
import random

import pygame


SCREEN_SIZE = (640, 400)
RENDER_SIZE = (320, 200)
FPS = 60
TITLE = "PyDoom"

FOV = math.radians(66.0)
MAX_DEPTH = 32.0
MOVE_SPEED = 3.8
TURN_SPEED = 2.9
MOUSE_SENSITIVITY = 0.003
PLAYER_RADIUS = 0.25
ACTOR_RADIUS = 0.3
TEX_SIZE = 64

MAP_WIDTH = 32
MAP_HEIGHT = 24

ROOMS = [
    (1, 1, 9, 7),
    (14, 1, 8, 6),
    (25, 2, 5, 7),
    (2, 13, 8, 8),
    (13, 10, 8, 8),
    (24, 13, 6, 8),
]

HALLS = [
    (9, 3, 6, 2),
    (21, 4, 5, 2),
    (4, 7, 2, 7),
    (9, 15, 5, 2),
    (26, 8, 2, 6),
    (20, 14, 5, 2),
    (16, 6, 2, 5),
]

START_POS = (3.5, 3.5)
ENEMY_SPAWNS = [(7.5, 2.5), (16.5, 3.5), (19.5, 5.5), (27.5, 4.5), (5.5, 17.5), (16.5, 13.5), (26.5, 17.5)]
MEDKIT_SPAWNS = [(8.5, 6.5), (20.5, 2.5), (28.5, 7.5), (3.5, 19.5), (14.5, 16.5), (25.5, 19.5)]
CLIP_SPAWNS = [(2.5, 6.5), (15.5, 2.5), (24.5, 14.5), (13.5, 17.5)]


def clamp(value, low, high):
    return max(low, min(high, value))


# --- текстуры и спрайты ------------------------------------------------------

def add_noise(surface, rng, spread):
    width, height = surface.get_size()
    for y in range(height):
        for x in range(width):
            red, green, blue = surface.get_at((x, y))[:3]
            delta = rng.randint(-spread, spread)
            color = (clamp(red + delta, 0, 255), clamp(green + delta, 0, 255), clamp(blue + delta, 0, 255))
            surface.set_at((x, y), color)


def make_brick():
    tex = pygame.Surface((TEX_SIZE, TEX_SIZE))
    rng = random.Random(11)
    tex.fill((56, 40, 34))
    for row in range(0, TEX_SIZE, 8):
        offset = 8 if (row // 8) % 2 else 0
        for x in range(-offset, TEX_SIZE, 16):
            tone = rng.randint(-24, 24)
            color = (clamp(150 + tone, 0, 255), clamp(78 + tone // 2, 0, 255), clamp(58 + tone // 3, 0, 255))
            pygame.draw.rect(tex, color, (x + 1, row + 1, 14, 6))
    add_noise(tex, rng, 9)
    return tex


def make_stone():
    tex = pygame.Surface((TEX_SIZE, TEX_SIZE))
    rng = random.Random(23)
    tex.fill((86, 86, 94))
    for _ in range(50):
        tone = rng.randint(-28, 28)
        color = (clamp(86 + tone, 0, 255), clamp(86 + tone, 0, 255), clamp(94 + tone, 0, 255))
        pygame.draw.circle(tex, color, (rng.randrange(TEX_SIZE), rng.randrange(TEX_SIZE)), rng.randint(3, 10))
    add_noise(tex, rng, 12)
    return tex


def make_tech():
    tex = pygame.Surface((TEX_SIZE, TEX_SIZE))
    tex.fill((42, 48, 56))
    for y in range(0, TEX_SIZE, 16):
        pygame.draw.rect(tex, (70, 80, 94), (2, y + 2, TEX_SIZE - 4, 12))
        pygame.draw.rect(tex, (30, 34, 40), (2, y + 13, TEX_SIZE - 4, 2))
    for x in range(6, TEX_SIZE, 16):
        pygame.draw.circle(tex, (150, 158, 170), (x, 8), 2)
        pygame.draw.circle(tex, (150, 158, 170), (x, 40), 2)
    pygame.draw.rect(tex, (176, 58, 42), (26, 26, 12, 6))
    add_noise(tex, random.Random(3), 5)
    return tex


def make_imp():
    surf = pygame.Surface((TEX_SIZE, TEX_SIZE), pygame.SRCALPHA)
    fur = (148, 62, 40)
    dark = (96, 38, 24)
    pygame.draw.rect(surf, dark, (22, 46, 8, 16))
    pygame.draw.rect(surf, dark, (34, 46, 8, 16))
    pygame.draw.ellipse(surf, fur, (16, 20, 32, 32))
    pygame.draw.rect(surf, fur, (9, 26, 8, 18))
    pygame.draw.rect(surf, fur, (47, 26, 8, 18))
    pygame.draw.polygon(surf, dark, [(9, 43), (17, 43), (13, 51)])
    pygame.draw.polygon(surf, dark, [(47, 43), (55, 43), (51, 51)])
    pygame.draw.circle(surf, fur, (32, 18), 12)
    pygame.draw.polygon(surf, dark, [(24, 10), (19, 1), (27, 8)])
    pygame.draw.polygon(surf, dark, [(40, 10), (45, 1), (37, 8)])
    pygame.draw.circle(surf, (250, 222, 62), (27, 16), 3)
    pygame.draw.circle(surf, (250, 222, 62), (37, 16), 3)
    pygame.draw.rect(surf, dark, (28, 24, 9, 3))
    return surf


def make_medkit():
    surf = pygame.Surface((TEX_SIZE, TEX_SIZE), pygame.SRCALPHA)
    pygame.draw.rect(surf, (230, 230, 236), (14, 22, 36, 24))
    pygame.draw.rect(surf, (198, 42, 42), (18, 26, 28, 16))
    pygame.draw.rect(surf, (250, 250, 250), (30, 27, 4, 14))
    pygame.draw.rect(surf, (250, 250, 250), (24, 32, 16, 4))
    return surf


def make_clip():
    surf = pygame.Surface((TEX_SIZE, TEX_SIZE), pygame.SRCALPHA)
    pygame.draw.rect(surf, (72, 76, 84), (20, 28, 24, 14))
    pygame.draw.rect(surf, (196, 168, 70), (22, 24, 20, 5))
    return surf


# --- мир ---------------------------------------------------------------------

def build_world():
    grid = [[1] * MAP_WIDTH for _ in range(MAP_HEIGHT)]
    for x, y, width, height in ROOMS + HALLS:
        for ty in range(y, y + height):
            for tx in range(x, x + width):
                if 0 < tx < MAP_WIDTH - 1 and 0 < ty < MAP_HEIGHT - 1:
                    grid[ty][tx] = 0
    rng = random.Random(20240)
    variants = [[rng.randrange(3) for _ in range(MAP_WIDTH)] for _ in range(MAP_HEIGHT)]
    return grid, variants


def cast_ray(grid, pos, direction):
    """Возвращает (перпендикулярная дистанция, сторона, координаты клетки)."""
    map_x = int(pos[0])
    map_y = int(pos[1])
    delta_x = abs(1.0 / direction[0]) if direction[0] != 0 else float("inf")
    delta_y = abs(1.0 / direction[1]) if direction[1] != 0 else float("inf")

    if direction[0] < 0:
        step_x = -1
        side_x = (pos[0] - map_x) * delta_x
    else:
        step_x = 1
        side_x = (map_x + 1.0 - pos[0]) * delta_x
    if direction[1] < 0:
        step_y = -1
        side_y = (pos[1] - map_y) * delta_y
    else:
        step_y = 1
        side_y = (map_y + 1.0 - pos[1]) * delta_y

    for _ in range(512):
        if side_x < side_y:
            side_x += delta_x
            map_x += step_x
            side = 0
        else:
            side_y += delta_y
            map_y += step_y
            side = 1
        if not (0 <= map_x < MAP_WIDTH and 0 <= map_y < MAP_HEIGHT):
            break
        if grid[map_y][map_x]:
            distance = side_x - delta_x if side == 0 else side_y - delta_y
            return max(distance, 0.01), side, clamp(map_x, 0, MAP_WIDTH - 1), clamp(map_y, 0, MAP_HEIGHT - 1)
    return MAX_DEPTH, 0, clamp(map_x, 0, MAP_WIDTH - 1), clamp(map_y, 0, MAP_HEIGHT - 1)


# --- игра --------------------------------------------------------------------

class Game:
    def __init__(self):
        pygame.display.set_mode(SCREEN_SIZE)
        pygame.display.set_caption(TITLE)
        self.screen = pygame.display.get_surface()
        self.render = pygame.Surface(RENDER_SIZE)
        self.clock = pygame.time.Clock()
        mono = "consolas,couriernew,dejavusansmono"
        self.font = pygame.font.SysFont(mono, 18, bold=True)
        self.big_font = pygame.font.SysFont(mono, 42, bold=True)
        self.textures = (make_brick(), make_stone(), make_tech())
        self.imp_sprite = make_imp()
        self.medkit_sprite = make_medkit()
        self.clip_sprite = make_clip()
        pygame.mouse.set_visible(False)
        self.reset()

    def reset(self):
        self.grid, self.variants = build_world()
        self.pos = [float(START_POS[0]), float(START_POS[1])]
        self.angle = 0.0
        self.health = 100.0
        self.ammo = 40
        self.kills = 0
        self.state = "play"
        self.shoot_timer = 0.0
        self.muzzle_timer = 0.0
        self.hurt_timer = 0.0
        self.walk_cycle = 0.0
        self.zbuffer = [MAX_DEPTH] * RENDER_SIZE[0]
        self.enemies = [{"x": x, "y": y, "hp": 50.0, "attack": 0.0, "alert": False} for x, y in ENEMY_SPAWNS]
        pickups = [{"kind": "medkit", "x": x, "y": y} for x, y in MEDKIT_SPAWNS]
        pickups += [{"kind": "clip", "x": x, "y": y} for x, y in CLIP_SPAWNS]
        self.pickups = pickups

    # --- вспомогательное -----------------------------------------------------

    def is_wall(self, x, y):
        if not (0 <= x < MAP_WIDTH and 0 <= y < MAP_HEIGHT):
            return True
        return bool(self.grid[y][x])

    def blocked(self, x, y, radius):
        for offset_x in (-radius, radius):
            for offset_y in (-radius, radius):
                if self.is_wall(int(x + offset_x), int(y + offset_y)):
                    return True
        return False

    def move_point(self, point, dir_x, dir_y, step, radius):
        pos_x = point["x"] if isinstance(point, dict) else point[0]
        pos_y = point["y"] if isinstance(point, dict) else point[1]

        next_x = pos_x + dir_x * step
        if not self.blocked(next_x, pos_y, radius):
            pos_x = next_x
        next_y = pos_y + dir_y * step
        if not self.blocked(pos_x, next_y, radius):
            pos_y = next_y

        if isinstance(point, dict):
            point["x"] = pos_x
            point["y"] = pos_y
        else:
            point[0] = pos_x
            point[1] = pos_y

    def line_of_sight(self, start, end):
        steps = int(math.hypot(end[0] - start[0], end[1] - start[1]) * 8) + 1
        for index in range(1, steps):
            ratio = index / float(steps)
            x = start[0] + (end[0] - start[0]) * ratio
            y = start[1] + (end[1] - start[1]) * ratio
            if self.is_wall(int(x), int(y)):
                return False
        return True

    # --- логика --------------------------------------------------------------

    def update(self, dt, keys):
        self.shoot_timer = max(0.0, self.shoot_timer - dt)
        self.muzzle_timer = max(0.0, self.muzzle_timer - dt)
        self.hurt_timer = max(0.0, self.hurt_timer - dt)

        if self.state != "play":
            return

        dir_x = math.cos(self.angle)
        dir_y = math.sin(self.angle)

        forward = 0.0
        strafe = 0.0
        turn = 0.0
        if keys[pygame.K_w] or keys[pygame.K_UP]:
            forward += 1.0
        if keys[pygame.K_s] or keys[pygame.K_DOWN]:
            forward -= 1.0
        if keys[pygame.K_d]:
            strafe += 1.0
        if keys[pygame.K_a]:
            strafe -= 1.0
        if keys[pygame.K_e] or keys[pygame.K_RIGHT]:
            turn += 1.0
        if keys[pygame.K_q] or keys[pygame.K_LEFT]:
            turn -= 1.0

        self.angle = (self.angle + turn * TURN_SPEED * dt) % math.tau

        if forward or strafe:
            move_x = dir_x * forward - dir_y * strafe
            move_y = dir_y * forward + dir_x * strafe
            length = math.hypot(move_x, move_y)
            self.move_point(self.pos, move_x / length, move_y / length, MOVE_SPEED * dt, PLAYER_RADIUS)
            self.walk_cycle += dt * 9.0

        for pickup in list(self.pickups):
            if math.hypot(pickup["x"] - self.pos[0], pickup["y"] - self.pos[1]) > 0.55:
                continue
            if pickup["kind"] == "medkit":
                if self.health >= 100.0:
                    continue
                self.health = min(100.0, self.health + 25.0)
            else:
                self.ammo += 20
            self.pickups.remove(pickup)

        for enemy in self.enemies:
            if enemy["hp"] <= 0:
                continue
            rel_x = self.pos[0] - enemy["x"]
            rel_y = self.pos[1] - enemy["y"]
            distance = math.hypot(rel_x, rel_y) or 0.001
            if distance < 14.0 and self.line_of_sight((enemy["x"], enemy["y"]), self.pos):
                enemy["alert"] = True
            if not enemy["alert"]:
                continue
            enemy["attack"] = max(0.0, enemy["attack"] - dt)
            if distance > 1.5:
                self.move_point(enemy, rel_x / distance, rel_y / distance, 1.5 * dt, ACTOR_RADIUS)
            if distance < 1.8 and enemy["attack"] <= 0.0:
                enemy["attack"] = 1.3
                self.health -= random.uniform(6.0, 12.0)
                self.hurt_timer = 0.35
                if self.health <= 0.0:
                    self.health = 0.0
                    self.state = "dead"

    def shoot(self):
        if self.state != "play" or self.shoot_timer > 0.0:
            return
        self.shoot_timer = 0.42
        self.muzzle_timer = 0.08
        if self.ammo <= 0:
            return
        self.ammo -= 1

        dir_x = math.cos(self.angle)
        dir_y = math.sin(self.angle)
        limit = cast_ray(self.grid, self.pos, (dir_x, dir_y))[0]

        target = None
        for enemy in self.enemies:
            if enemy["hp"] <= 0:
                continue
            rel_x = enemy["x"] - self.pos[0]
            rel_y = enemy["y"] - self.pos[1]
            projection = rel_x * dir_x + rel_y * dir_y
            offset = abs(rel_x * -dir_y + rel_y * dir_x)
            if projection <= 0.0 or projection >= limit or offset > 0.42:
                continue
            if target is None or projection < target[0]:
                target = (projection, enemy)

        if target is not None:
            enemy = target[1]
            enemy["hp"] -= 25.0
            enemy["alert"] = True
            if enemy["hp"] <= 0 and self.state == "play":
                self.kills += 1
                if all(item["hp"] <= 0 for item in self.enemies):
                    self.state = "won"

    # --- отрисовка -----------------------------------------------------------

    def draw_world(self):
        width, height = RENDER_SIZE
        dir_x = math.cos(self.angle)
        dir_y = math.sin(self.angle)
        plane_scale = math.tan(FOV / 2.0)
        plane_x = -dir_y * plane_scale
        plane_y = dir_x * plane_scale

        self.render.fill((18, 18, 24))
        pygame.draw.rect(self.render, (42, 36, 30), (0, height // 2, width, height - height // 2))

        for column in range(width):
            camera_x = 2.0 * column / width - 1.0
            ray_x = dir_x + plane_x * camera_x
            ray_y = dir_y + plane_y * camera_x
            distance, side, map_x, map_y = cast_ray(self.grid, self.pos, (ray_x, ray_y))
            self.zbuffer[column] = distance

            line_height = min(int(height / distance), height * 8)
            top = height // 2 - line_height // 2

            wall_position = self.pos[1] + distance * ray_y if side == 0 else self.pos[0] + distance * ray_x
            wall_position -= math.floor(wall_position)
            tex_x = int(wall_position * TEX_SIZE)
            if (side == 0 and ray_x > 0) or (side == 1 and ray_y < 0):
                tex_x = TEX_SIZE - tex_x - 1

            variant = self.variants[map_y][map_x]
            stripe = self.textures[variant].subsurface((clamp(tex_x, 0, TEX_SIZE - 1), 0, 1, TEX_SIZE))

            visible_top = max(0, top)
            visible_bottom = min(height, top + line_height)
            if visible_bottom > visible_top:
                strip = pygame.transform.scale(stripe, (1, line_height))
                crop = strip.subsurface((0, visible_top - top, 1, visible_bottom - visible_top))
                self.render.blit(crop, (column, visible_top))

                fog = clamp(int(235 * (distance / MAX_DEPTH) ** 0.7 * (1.35 if side else 1.0)), 0, 240)
                if fog:
                    shade = pygame.Surface((1, visible_bottom - visible_top), pygame.SRCALPHA)
                    shade.fill((0, 0, 0, fog))
                    self.render.blit(shade, (column, visible_top))

        self.draw_sprites(dir_x, dir_y, plane_x, plane_y, width, height)

    def draw_sprites(self, dir_x, dir_y, plane_x, plane_y, width, height):
        sprites = [(enemy["x"], enemy["y"], self.imp_sprite, 1.0) for enemy in self.enemies if enemy["hp"] > 0]
        sprites += [(item["x"], item["y"], self.medkit_sprite if item["kind"] == "medkit" else self.clip_sprite, 0.45)
                    for item in self.pickups]
        sprites.sort(key=lambda item: -((item[0] - self.pos[0]) ** 2 + (item[1] - self.pos[1]) ** 2))

        det = plane_x * dir_y - dir_x * plane_y
        if abs(det) < 1e-6:
            return

        for sprite_x, sprite_y, image, scale in sprites:
            rel_x = sprite_x - self.pos[0]
            rel_y = sprite_y - self.pos[1]
            transform_x = (dir_y * rel_x - dir_x * rel_y) / det
            transform_y = (-plane_y * rel_x + plane_x * rel_y) / det
            if transform_y <= 0.15:
                continue

            cell_height = height / transform_y
            size = int(cell_height * scale)
            if size < 1 or size > height * 6:
                continue
            top = height // 2 - size // 2 if scale >= 1.0 else int(height // 2 + cell_height // 2 - size)
            left = int((width / 2) * (1 + transform_x / transform_y)) - size // 2

            scaled = pygame.transform.scale(image, (size, size))
            fog = clamp(int(235 * (transform_y / MAX_DEPTH) ** 0.7), 0, 240)
            shadow = pygame.Surface((size, size), pygame.SRCALPHA)
            if fog:
                shadow.fill((0, 0, 0, fog))

            column = max(0, left)
            end = min(width, left + size)
            while column < end:
                if self.zbuffer[column] <= transform_y:
                    column += 1
                    continue
                run_start = column
                while column < end and self.zbuffer[column] > transform_y:
                    column += 1
                area = pygame.Rect(run_start - left, 0, column - run_start, size)
                self.render.blit(scaled, (run_start, top), area)
                if fog:
                    self.render.blit(shadow, (run_start, top), area)

    def draw_weapon(self):
        width, height = self.screen.get_size()
        bob_x = math.sin(self.walk_cycle) * 7
        bob_y = abs(math.cos(self.walk_cycle)) * 6
        recoil = int(20 * (self.shoot_timer / 0.42)) if self.shoot_timer > 0.0 else 0
        center_x = width // 2 + int(bob_x)
        base_y = height - 34 - 96 + int(bob_y) + recoil

        pygame.draw.rect(self.screen, (60, 62, 70), (center_x - 10, base_y, 20, 78))
        pygame.draw.rect(self.screen, (34, 35, 40), (center_x - 6, base_y + 6, 12, 68))
        pygame.draw.rect(self.screen, (96, 64, 38), (center_x - 17, base_y + 62, 34, 34))
        pygame.draw.rect(self.screen, (168, 120, 84), (center_x - 30, base_y + 70, 24, 28))
        pygame.draw.rect(self.screen, (168, 120, 84), (center_x + 8, base_y + 70, 24, 28))

        if self.muzzle_timer > 0.0:
            tip = (center_x, base_y - 4)
            pygame.draw.polygon(self.screen, (255, 216, 96), [(tip[0], tip[1] - 26), (tip[0] + 13, tip[1] - 4), (tip[0] - 13, tip[1] - 4)])
            pygame.draw.circle(self.screen, (255, 248, 190), tip, 7)

        cross = (width // 2, height // 2)
        pygame.draw.line(self.screen, (110, 220, 130), (cross[0] - 8, cross[1]), (cross[0] - 3, cross[1]))
        pygame.draw.line(self.screen, (110, 220, 130), (cross[0] + 3, cross[1]), (cross[0] + 8, cross[1]))
        pygame.draw.line(self.screen, (110, 220, 130), (cross[0], cross[1] - 8), (cross[0], cross[1] - 3))
        pygame.draw.line(self.screen, (110, 220, 130), (cross[0], cross[1] + 3), (cross[0], cross[1] + 8))

    def draw_minimap(self):
        cell = 5
        origin_x = SCREEN_SIZE[0] - MAP_WIDTH * cell - 12
        origin_y = 12
        for y in range(MAP_HEIGHT):
            for x in range(MAP_WIDTH):
                color = (58, 58, 66) if self.grid[y][x] else (24, 24, 30)
                rect = pygame.Rect(origin_x + x * cell, origin_y + y * cell, cell, cell)
                pygame.draw.rect(self.screen, color, rect)
        for item in self.pickups:
            color = (90, 210, 120) if item["kind"] == "medkit" else (210, 190, 90)
            pygame.draw.circle(self.screen, color, (int(origin_x + item["x"] * cell), int(origin_y + item["y"] * cell)), 2)
        for enemy in self.enemies:
            if enemy["hp"] > 0:
                pygame.draw.circle(self.screen, (216, 60, 48), (int(origin_x + enemy["x"] * cell), int(origin_y + enemy["y"] * cell)), 2)
        player = (origin_x + self.pos[0] * cell, origin_y + self.pos[1] * cell)
        pygame.draw.circle(self.screen, (240, 230, 90), (int(player[0]), int(player[1])), 3)
        pygame.draw.line(self.screen, (240, 230, 90), player,
                         (player[0] + math.cos(self.angle) * 10, player[1] + math.sin(self.angle) * 10), 2)

    def draw_hud(self):
        width, height = self.screen.get_size()
        bar = pygame.Rect(0, height - 34, width, 34)
        pygame.draw.rect(self.screen, (26, 26, 30), bar)
        pygame.draw.line(self.screen, (72, 72, 80), bar.topleft, bar.topright, 2)

        health = self.font.render("HEALTH %d%%" % max(0, int(self.health)), True, (206, 52, 44))
        ammo = self.font.render("AMMO %d" % self.ammo, True, (214, 190, 70))
        kills = self.font.render("KILLS %d/%d" % (self.kills, len(ENEMY_SPAWNS)), True, (182, 182, 188))
        self.screen.blit(health, (14, height - 27))
        self.screen.blit(ammo, (190, height - 27))
        self.screen.blit(kills, (320, height - 27))

        self.draw_minimap()

        if self.hurt_timer > 0.0:
            flash = pygame.Surface((width, height), pygame.SRCALPHA)
            flash.fill((190, 24, 24, int(120 * self.hurt_timer / 0.35)))
            self.screen.blit(flash, (0, 0))

        if self.state != "play":
            overlay = pygame.Surface((width, height), pygame.SRCALPHA)
            overlay.fill((0, 0, 0, 170))
            self.screen.blit(overlay, (0, 0))
            title = "YOU DIED" if self.state == "dead" else "LEVEL CLEARED"
            color = (204, 44, 44) if self.state == "dead" else (116, 202, 96)
            message = self.big_font.render(title, True, color)
            hint = self.font.render("PRESS R TO RESTART", True, (200, 200, 206))
            self.screen.blit(message, message.get_rect(center=(width // 2, height // 2 - 18)))
            self.screen.blit(hint, hint.get_rect(center=(width // 2, height // 2 + 24)))

    def draw(self):
        self.draw_world()
        self.screen.blit(pygame.transform.scale(self.render, SCREEN_SIZE), (0, 0))
        self.draw_weapon()
        self.draw_hud()
        pygame.display.flip()


def main():
    pygame.init()
    game = Game()
    while True:
        dt = min(game.clock.tick(FPS) / 1000.0, 0.05)
        for event in pygame.event.get():
            if event.type == pygame.QUIT:
                return
            if event.type == pygame.KEYDOWN:
                if event.key == pygame.K_ESCAPE:
                    return
                elif event.key == pygame.K_SPACE:
                    game.shoot()
                elif event.key == pygame.K_r and game.state != "play":
                    game.reset()
            elif event.type == pygame.MOUSEMOTION:
                game.angle = (game.angle + event.rel[0] * MOUSE_SENSITIVITY) % math.tau
            elif event.type == pygame.MOUSEBUTTONDOWN and event.button == 1:
                game.shoot()
        game.update(dt, pygame.key.get_pressed())
        game.draw()


if __name__ == "__main__":
    main()