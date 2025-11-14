from vbo import VBO
from shader_program import ShaderProgram


class VAO:
    def __init__(self, ctx):
        self.ctx = ctx
        self.vbo = VBO(ctx)
        self.program = ShaderProgram(ctx)
        self.vaos = dict()

        self.vaos['cube'] = self.get_vao(
            program=self.program.programs['default'],
            vbo = self.vbo.vbos['cube'])

        self.vaos['shadow_cube'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo = self.vbo.vbos['cube'])

        self.vaos['chessboard'] = self.get_vao(
            program=self.program.programs['default'],
            vbo=self.vbo.vbos['chessboard'])

        self.vaos['shadow_chessboard'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo=self.vbo.vbos['chessboard'])
        
        self.vaos['pawn_black'] = self.get_vao(
            program=self.program.programs['default'],
            vbo=self.vbo.vbos['pawn_black'])
        
        self.vaos['shadow_pawn_black'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo=self.vbo.vbos['pawn_black'])
        
        self.vaos['pawn_white'] = self.get_vao(
            program=self.program.programs['default'],
            vbo=self.vbo.vbos['pawn_white'])

        self.vaos['shadow_pawn_white'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo=self.vbo.vbos['pawn_white'])

        self.vaos['rook'] = self.get_vao(
            program=self.program.programs['default'],
            vbo=self.vbo.vbos['rook'])

        self.vaos['shadow_rook'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo=self.vbo.vbos['rook'])
        
        self.vaos['king_black'] = self.get_vao(
            program=self.program.programs['default'],
            vbo=self.vbo.vbos['king_black'])

        self.vaos['shadow_king_black'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo=self.vbo.vbos['king_black'])
        
        self.vaos['king_white'] = self.get_vao(
            program=self.program.programs['default'],
            vbo=self.vbo.vbos['king_white'])

        self.vaos['shadow_king_white'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo=self.vbo.vbos['king_white'])
        
        self.vaos['knight_white'] = self.get_vao(
            program=self.program.programs['default'],
            vbo=self.vbo.vbos['knight_white'])

        self.vaos['shadow_knight_white'] = self.get_vao(
            program=self.program.programs['shadow_map'],
            vbo=self.vbo.vbos['knight_white'])

        self.vaos['skybox'] = self.get_vao(
            program=self.program.programs['skybox'],
            vbo=self.vbo.vbos['skybox'])

        self.vaos['advanced_skybox'] = self.get_vao(
            program=self.program.programs['advanced_skybox'],
            vbo=self.vbo.vbos['advanced_skybox'])

    def get_vao(self, program, vbo):
        vao = self.ctx.vertex_array(program, [(vbo.vbo, vbo.format, *vbo.attribs)], skip_errors=True)
        return vao

    def destroy(self):
        self.vbo.destroy()
        self.program.destroy()