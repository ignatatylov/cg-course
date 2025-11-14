from model import *
from pyglm import glm

CHESS_Y_POS = 2
CELL_SIZE = 10.0
FIGURE_SCALE = 1.0
BOARD_OFFSET_X = 0.0
BOARD_OFFSET_Z = 0.0
OFFSET_X = 0.35
OFFSET_Z = 3.05
CELL_SIZE_OFFSET = 0.45

class Scene:
    def __init__(self, app):
        self.app = app
        self.objects = []
        
        self.animation_duration = 0.5
        self.animation_delay = 0.5
        self.initial_start_time = 2.0
        self.is_castling = True
        
        self.load() 
        
        self.skybox = AdvancedSkyBox(app)

    def add_object(self, obj):
        self.objects.append(obj)
    
    def get_board_pos(self, col, row):
        x = (col - 3.5) * CELL_SIZE + BOARD_OFFSET_X
        z = (row - 3.5) * CELL_SIZE + BOARD_OFFSET_Z
        return glm.vec3(x, CHESS_Y_POS, z)

    def load(self):
        app = self.app
        add = self.add_object

        add(Chessboard(app, pos=(BOARD_OFFSET_X, 0, BOARD_OFFSET_Z)))

        king_black_start_pos = self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        king_black_mid_pos = self.get_board_pos(OFFSET_X + 8 * CELL_SIZE_OFFSET, OFFSET_Z)
        king_black_end_pos = self.get_board_pos(OFFSET_X + 9 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)

        king_white_start_pos = self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        
        rook_start_pos = self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        rook_end_pos = self.get_board_pos(OFFSET_X + 4.8 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        
        pawn_pos = self.get_board_pos(OFFSET_X, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        
        self.king_black = KingBlack(app, pos=king_black_start_pos, scale=FIGURE_SCALE)
        self.king_white = KingWhite(app, pos=king_white_start_pos, scale=FIGURE_SCALE)
        self.rook = Rook(app, pos=rook_start_pos, scale=FIGURE_SCALE)
        add(self.king_black)
        add(self.king_white)
        add(self.rook)
        add(PawnBlack(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 1 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        add(PawnBlack(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 2 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        add(PawnBlack(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 5 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        add(PawnBlack(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 6 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        add(PawnBlack(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
        add(PawnBlack(app, pos=pawn_pos, scale=FIGURE_SCALE))

        pawn_pos = self.get_board_pos(OFFSET_X + 7.2 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        add(PawnWhite(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 8.2 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        add(PawnWhite(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 9.2 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        add(PawnWhite(app, pos=pawn_pos, scale=FIGURE_SCALE))

        pawn_pos = self.get_board_pos(OFFSET_X + 12.2 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        add(PawnWhite(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 13.2 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        add(PawnWhite(app, pos=pawn_pos, scale=FIGURE_SCALE))
        pawn_pos = self.get_board_pos(OFFSET_X + 14.2 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        add(PawnWhite(app, pos=pawn_pos, scale=FIGURE_SCALE))

        knight_pos = self.get_board_pos(OFFSET_X + 7.1 * CELL_SIZE_OFFSET, OFFSET_Z + 0.9 * CELL_SIZE_OFFSET)
        add(KnightWhite(app, pos=knight_pos, scale=FIGURE_SCALE))
        knight_pos = self.get_board_pos(OFFSET_X + 10.1 * CELL_SIZE_OFFSET, OFFSET_Z - 0.2 * CELL_SIZE_OFFSET)
        add(KnightWhite(app, pos=knight_pos, scale=FIGURE_SCALE))
        
        self.rook_anim_castling = AnimatedObject(
            start_pos=rook_start_pos, end_pos=rook_end_pos, 
            duration=self.animation_duration * 2 + self.animation_delay,
            start_time=self.initial_start_time
        )
        self.rook.animation = self.rook_anim_castling 
        
        self.king_anim_step1 = AnimatedObject(
            start_pos=king_black_start_pos, end_pos=king_black_mid_pos, 
            duration=self.animation_duration, start_time=self.initial_start_time
        )
        self.king_anim_step2 = AnimatedObject(
            start_pos=king_black_mid_pos, end_pos=king_black_end_pos, 
            duration=self.animation_duration, 
            start_time=self.initial_start_time + self.animation_duration + self.animation_delay
        )
        
        self.king_black.animation = self.king_anim_step1 


    def update(self):
        current_time = self.app.time
        
        if (self.king_black.animation is self.king_anim_step1 and 
            not self.king_anim_step1.is_moving):
            self.king_black.animation = self.king_anim_step2
            
        if not self.king_anim_step2.is_moving:
            
            self.is_castling = not self.is_castling
            
            if self.is_castling:
                sK, mK, eK = self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET), self.get_board_pos(OFFSET_X + 9 * CELL_SIZE_OFFSET, OFFSET_Z), self.get_board_pos(OFFSET_X + 9 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
                sR, eR = self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET), self.get_board_pos(OFFSET_X + 4.8 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
            else:
                sK, mK, eK = self.get_board_pos(OFFSET_X + 9 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET), self.get_board_pos(OFFSET_X + 9 * CELL_SIZE_OFFSET, OFFSET_Z), self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
                sR, eR = self.get_board_pos(OFFSET_X + 4.8 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET), self.get_board_pos(OFFSET_X + 7 * CELL_SIZE_OFFSET, OFFSET_Z + 1 * CELL_SIZE_OFFSET)
            
            new_start_time = current_time + self.animation_delay 
            
            self.king_anim_step1 = AnimatedObject(
                start_pos=sK, end_pos=mK, 
                duration=self.animation_duration, start_time=new_start_time
            )
            self.king_anim_step2 = AnimatedObject(
                start_pos=mK, end_pos=eK, 
                duration=self.animation_duration, 
                start_time=new_start_time + self.animation_duration + self.animation_delay
            )
            self.rook_anim_castling = AnimatedObject(
                start_pos=sR, end_pos=eR, 
                duration=self.animation_duration * 2 + self.animation_delay, 
                start_time=new_start_time
            )
            
            self.king_black.animation = self.king_anim_step1
            self.rook.animation = self.rook_anim_castling

        for obj in self.objects:
             obj.update()