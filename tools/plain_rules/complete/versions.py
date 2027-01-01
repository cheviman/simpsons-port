"""The comments of what only the versions for two players keep: their views of an object and their records (symbols.txt has those of the
game for four)"""
S = "\t\tstruct\n\t\t{\n"


def view(before, name, what, members):
    """[(the view as it is, as it is with its comments)]: 'members' {a member of it: its comment}"""
    after = before
    for member, comment in members.items():
        line = next(line for line in before.split("\n") if line.endswith(f" {member};"))
        after = after.replace(line, f"{line}  /* {comment} */")
    end = f"\t\t}} {name};\n"
    return S + before + end, f"\t\t/* {what}. pad_: the bytes of the object that this view does not name */\n" + S + after + end


B = "\t\t\tuint8_t "
HEADERS = {"ram.h": [
    view(f"{B}pad_1[27];\n{B}out_of_sight;\n", "hidden_item", "what an item that the stages hide keeps (game_rules.hidden_items)",
         {"out_of_sight": "not 0 for one that is not seen: it shows a hit's sparks when it is found"}),
    view(f"{B}pad_1[28];\n{B}landed_type;\n", "released_item", "what an item that something hit lets out keeps (game_rules.hidden_items)",
         {"landed_type": "the type of object it turns into where it lands"}),
    view(f"{B}pad_1[3];\n{B}wait;\n{B}pad_2[1];\n{B}walk_frames;\n{B}resting_animation;\n", "reunion_crowd",
         "what each one more who comes to the reunion keeps (game_rules.longer_ending)",
         {"wait": "the frames before it walks in", "walk_frames": "the frames it has left to walk",
          "resting_animation": "its animation once it stands"}),
    view(f"{B}pad_1[6];\n{B}counted;\n", "vital_bonus", "what a player keeps as its health left is counted (game_rules.vital_bonus)",
         {"counted": "what is counted so far, two decimal digits"}),
    (f"{B}over_floor;\n", f"{B}over_floor;  /* not 0 until something in the floor's map ahead has stopped it (game_rules.object_details) */\n"),
    (f"{B}ninjas_let_in;\n", f"{B}ninjas_let_in;  /* ninjas it has let in: past 10 no more come (game_rules.boss_balance) */\n"),
    (f"{B}vital_step;\n", f"{B}vital_step;  /* the step of the count of the health left, 0 with none (game_rules.vital_bonus) */\n"),
    ("struct seat_input\n{", "/* the controls of a seat */\nstruct seat_input\n{"),
    ("struct game_seats\n{\n\tstruct seat_input inputs[SEATS];\n",
     "/* the two seats, and who has which character (game_rules.choose_character) */\nstruct game_seats\n{\n\tstruct seat_input inputs[SEATS];   /* their controls */\n"),
    ("struct title_card_counts\n{", "/* what a stage's title card counts (game_rules.later_fixes) */\nstruct title_card_counts\n{"),
    ("struct maggie_jumps\n{", "/* what the Maggies of the name entry jump by (game_rules.longer_ending) */\nstruct maggie_jumps\n{"),
]}
