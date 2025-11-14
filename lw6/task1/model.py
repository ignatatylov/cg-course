import moderngl as mgl
import numpy as np
from pyglm import glm

class AnimatedObject:
    def __init__(self, start_pos, end_pos, duration=1.0, start_time=0.0):
        self.start_pos = glm.vec3(start_pos)
        self.end_pos = glm.vec3(end_pos)
        self.duration = duration
        self.start_time = start_time
        self.is_moving = True

    def get_position(self, current_time):
        # Если время еще не наступило, остаемся на начальной позиции
        if current_time < self.start_time:
            return self.start_pos
        
        # Нормализованное время (от 0.0 до 1.0)
        elapsed_time = current_time - self.start_time
        t = min(elapsed_time / self.duration, 1.0)
        
        if t >= 1.0:
            self.is_moving = False
            return self.end_pos
        
        # Линейная интерполяция: start_pos * (1 - t) + end_pos * t
        new_pos = self.start_pos * (1 - t) + self.end_pos * t
        return new_pos
    
class BaseModel:
    def __init__(self, app, vao_name, tex_id, pos=(0, 0, 0), rot=(0, 0, 0), scale=(1, 1, 1)):
        self.app = app

        self.pos = glm.vec3(pos)
        self.vao_name = vao_name
        self.rot = glm.vec3([glm.radians(a) for a in rot])
        self.scale = scale
        self.m_model = self.get_model_matrix()
        self.tex_id = tex_id
        self.vao = app.mesh.vao.vaos[vao_name]
        self.program = self.vao.program
        self.camera = self.app.camera
        # Анимация
        self.animation = None

    def update(self):
        # Обновление позиции, если есть анимация
        if self.animation and self.animation.is_moving:
            self.pos = self.animation.get_position(self.app.time)
            
    def get_model_matrix(self):
        m_model = glm.mat4()
        # translate
        m_model = glm.translate(m_model, self.pos)
        # rotate
        m_model = glm.rotate(m_model, self.rot.z, glm.vec3(0, 0, 1))
        m_model = glm.rotate(m_model, self.rot.y, glm.vec3(0, 1, 0))
        m_model = glm.rotate(m_model, self.rot.x, glm.vec3(1, 0, 0))
        # scale
        m_model = glm.scale(m_model, self.scale)
        return m_model

    def get_translate_matrix(self):
        m_model = glm.mat4()
        m_model = glm.translate(m_model, self.pos)

    def render(self):
        self.update()
        self.vao.render()


class ExtendedBaseModel(BaseModel):
    def __init__(self, app, vao_name, tex_id, pos, rot, scale):
        super().__init__(app, vao_name, tex_id, pos, rot, scale)
        self.on_init()

    def update(self):
        super().update()
        self.m_model = self.get_model_matrix()
        self.texture.use(location=0)
        self.program['camPos'].write(self.camera.position)
        self.program['m_view'].write(self.camera.m_view)
        self.program['m_model'].write(self.m_model)

    def update_shadow(self):
        self.shadow_program['m_model'].write(self.m_model)

    def render_shadow(self):
        self.update_shadow()
        self.shadow_vao.render()

    def on_init(self):
        self.program['m_view_light'].write(self.app.light.m_view_light)
        # resolution
        self.program['u_resolution'].write(glm.vec2(self.app.WIN_SIZE))
        # depth texture
        self.depth_texture = self.app.mesh.texture.textures['depth_texture']
        self.program['shadowMap'] = 1
        self.depth_texture.use(location=1)
        # shadow
        self.shadow_vao = self.app.mesh.vao.vaos['shadow_' + self.vao_name]
        self.shadow_program = self.shadow_vao.program
        self.shadow_program['m_proj'].write(self.camera.m_proj)
        self.shadow_program['m_view_light'].write(self.app.light.m_view_light)
        self.shadow_program['m_model'].write(self.m_model)
        # texture
        self.texture = self.app.mesh.texture.textures[self.tex_id]
        self.program['u_texture_0'] = 0
        self.texture.use(location=0)
        # mvp
        self.program['m_proj'].write(self.camera.m_proj)
        self.program['m_view'].write(self.camera.m_view)
        self.program['m_model'].write(self.m_model)
        # light
        self.program['light.position'].write(self.app.light.position)
        self.program['light.Ia'].write(self.app.light.Ia)
        self.program['light.Id'].write(self.app.light.Id)
        self.program['light.Is'].write(self.app.light.Is)


class Cube(ExtendedBaseModel):
    def __init__(self, app, vao_name='cube', tex_id=0, pos=(0, 0, 0), rot=(0, 0, 0), scale=(1, 1, 1)):
        super().__init__(app, vao_name, tex_id, pos, rot, scale)


class Chessboard(ExtendedBaseModel):
    def __init__(self, app, vao_name='chessboard', tex_id='chessboard',
                 pos=(0, 0, 0), rot=(-90, 0, 0), scale=(1, 1, 1)):
        super().__init__(app, vao_name, tex_id, pos, rot, scale)

class KingBlack(ExtendedBaseModel):
    def __init__(self, app, pos=(0, 0, 0), scale=1.0, **kwargs): 
        super().__init__(app, vao_name='king_black', tex_id='king_black', 
                         pos=pos, rot=(-90, 0, 0), scale=(scale, scale, scale))
        
class KingWhite(ExtendedBaseModel):
    def __init__(self, app, pos=(0, 0, 0), scale=1.0, **kwargs): 
        super().__init__(app, vao_name='king_white', tex_id='king_white', 
                         pos=pos, rot=(-90, 0, 0), scale=(scale, scale, scale))

class Rook(ExtendedBaseModel):
    def __init__(self, app, pos=(0, 0, 0), scale=1.0, **kwargs):
        super().__init__(app, vao_name='rook', tex_id='rook', 
                         pos=pos, rot=(-90, 0, 0), scale=(scale, scale, scale))
                         
class PawnBlack(ExtendedBaseModel):
    def __init__(self, app, pos=(0, 0, 0), scale=1.0, **kwargs):
        super().__init__(app, vao_name='pawn_black', tex_id='pawn_black', 
                         pos=pos, rot=(-90, 0, 0), scale=(scale, scale, scale))
        
class PawnWhite(ExtendedBaseModel):
    def __init__(self, app, pos=(0, 0, 0), scale=1.0, **kwargs):
        super().__init__(app, vao_name='pawn_white', tex_id='pawn_white', 
                         pos=pos, rot=(-90, 0, 0), scale=(scale, scale, scale))
        
class KnightWhite(ExtendedBaseModel):
    def __init__(self, app, pos=(0, 0, 0), scale=1.0, **kwargs):
        super().__init__(app, vao_name='knight_white', tex_id='knight_white', 
                         pos=pos, rot=(-90, 0, 0), scale=(scale, scale, scale))

class AdvancedSkyBox(BaseModel):
    def __init__(self, app, vao_name='advanced_skybox', tex_id='skybox',
                 pos=(0, 0, 0), rot=(0, 0, 0), scale=(1, 1, 1)):
        super().__init__(app, vao_name, tex_id, pos, rot, scale)
        self.on_init()

    def update(self):
        m_view = glm.mat4(glm.mat3(self.camera.m_view))
        self.program['m_invProjView'].write(glm.inverse(self.camera.m_proj * m_view))

    def on_init(self):
        # texture
        self.texture = self.app.mesh.texture.textures[self.tex_id]
        self.program['u_texture_skybox'] = 0
        self.texture.use(location=0)



















