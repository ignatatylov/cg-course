import pygame as pg
import moderngl as mgl
from pyglm import glm

class Texture:
    def __init__(self, app):
        self.app = app
        self.ctx = app.ctx
        self.textures = dict()
        self.textures[0] = self.get_texture(path='textures/img.png')
        self.textures[1] = self.get_texture(path='textures/img_1.png')
        self.textures[2] = self.get_texture(path='textures/img_2.png')
        self.textures['skybox'] = self.get_texture_cube(dir_path='textures/skybox1/', ext='png')
        self.textures['depth_texture'] = self.get_depth_texture()
        self.textures['chessboard'] = self.get_texture(path='objects/10586_Chess Board_v1_diffuse.JPG')
        self.textures['king_black'] = self.get_texture(path='objects/12932_WoodenChessKingSideB_Diffuse.jpg')
        self.textures['king_white'] = self.get_texture(path='objects/12217_rocket_v1_l1.jpg')
        self.textures['pawn_black'] = self.get_texture(path='objects/12937_WoodenChessPawnSideB_diffuse.jpg')
        self.textures['pawn_white'] = self.get_texture(path='objects/12931_WoodenChessPawnSideA_diffuse.jpg')
        self.textures['rook'] = self.get_texture(path='objects/12934_WoodenChessRookSideB_Diffuse.jpg')
        self.textures['knight_white'] = self.get_texture(path='objects/12930_WoodenChessNightSideA_diffuse.jpg')

    def get_depth_texture(self):
        depth_texture = self.ctx.depth_texture(self.app.WIN_SIZE)
        depth_texture.repeat_x = False
        depth_texture.repeat_y = False
        return depth_texture

    def get_texture_cube(self, dir_path, ext='png'):
        faces = ['right', 'left', 'top', 'bottom'] + ['front', 'back'][::-1]

        textures = []
        for face in faces:
            texture = pg.image.load(dir_path + f'{face}.{ext}').convert()
            if face in ['right', 'left', 'front', 'back']:
                texture = pg.transform.flip(texture, flip_x=True, flip_y=False)
            else:
                texture = pg.transform.flip(texture, flip_x=False, flip_y=True)
            textures.append(texture)

        size = textures[0].get_size()
        texture_cube = self.ctx.texture_cube(size=size, components=3, data=None)

        for i in range(6):
            texture_data = pg.image.tostring(textures[i], 'RGB')
            texture_cube.write(face=i, data=texture_data)

        return texture_cube

    def get_texture(self, path):
        texture = pg.image.load(path).convert()
        texture = pg.transform.flip(texture, flip_x=False, flip_y=True)
        texture = self.ctx.texture(size=texture.get_size(), components=3,
                                   data=pg.image.tostring(texture, 'RGB'))

        texture.filter = (mgl.LINEAR_MIPMAP_LINEAR, mgl.LINEAR)
        texture.build_mipmaps()
 
        texture.anisotropy = 32.0
        return texture

    def destroy(self):
        [tex.release() for tex in self.textures.values()]