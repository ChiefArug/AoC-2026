import re
import scipy.linalg



__indent=""
og_print=print
def indent_print(text: str):
    og_print(f"{__indent}{text}")
print=indent_print
def indent():
    global __indent
    __indent+="  "
def unindent():
    global __indent
    __indent=__indent[2:]


class Info:
    def __init__(self, name: str):
        self.name = name
        self.x = -1
        self.y = -1

    def pos(self, seen: set[str]):
        if (self.x > 0 and self.y > 0):
            return (self.x, self.y)

        n = self.get_pos(seen)
        (x, y) = n
        self.x = x
        self.y = y
        return (x, y)

    def __repr__(self):
        return f"{self.__class__.__name__}('{self.name}')"

location = re.compile(r"([A-Z]+) is at (\d+),(\d+)")
class Location(Info):
    def __init__(self, name, x: int, y: int):
        super().__init__(name)
        self.x = x
        self.y = y

    def inverse_connections(self):
        return []

    def __repr__(self):
        return f"{self.__class__.__name__}('{self.name}', {self.x}, {self.y})"

distance = re.compile(r"([A-Z]+) is ([+-]\d+),([+-]\d+) from ([A-Z]+)")
class Distance(Info):
    def __init__(self, name: str, x: int, y: int, src: str):
        super().__init__(name)
        self.offset = (x,y)
        self.src = src

    def inverse_connections(self):
        (x, y) = self.offset
        return [Distance(self.src, -x, -y, self.name)]

    def get_pos(self, seen: set[str]):
        (src_x, src_y) = get_info_pos(self.src, seen)
        return (src_x + self.offset[0], src_y + self.offset[1])

    
    def __repr__(self):
        return f"{self.__class__.__name__}('{self.name}', {self.offset} from {self.src})"

between = re.compile(r"([A-Z]+) is between ([A-Z]+) and ([A-Z]+)")
class Between(Info):
    def __init__(self, name: str, src1: str, src2: str):
        super().__init__(name)
        self.src1 = src1
        self.src2 = src2

    def inverse_connections(self):
        return [
            StuckBetween(self.src1, info.name, self.src2),
            StuckBetween(self.src2, info.name, self.src1)
        ]

    def get_pos(self, seen: set[str]):
        try:
            (src1_x, src1_y) = get_info_pos(self.src1, seen)
            (src2_x, src2_y) = get_info_pos(self.src2, seen)

            x = src1_x + ((src2_x - src1_x) / 2)
            y = src1_y + ((src2_y - src1_y) / 2)
            return (int(x), int(y))
        except NotMeException:
            print(f"Emergency backup for {self.name}:")
            key = tuple(sorted([self.src1, self.src2]))
            friends = betweens[key]
            
            for friend in friends:
                if friend != self and friend not in seen:
                    friendSeen = seen.copy()
                    friendSeen.add(friend)
                    indent()
                    print(f"Between {self.name} Friend: {friend}")
                    try:
                        friend.get_pos(friendSeen)
                    except NotMeException:
                        pass
                    finally:
                        unindent()
            print(f"Trying second emergency backup for {self.name}")
            child1: list[Distance] = [i for i in infos[self.src1] if isinstance(i, Distance)]
            child2: list[Distance] = [i for i in infos[self.src2] if isinstance(i, Distance)]

            for child1Distance in child1:
                for child2Distance in child2:
                    if child1Distance.offset != child2Distance.offset:
                        print(f"{child1Distance.name}.offset != {child2Distance.name}.offset")
                        continue
                    key = tuple(sorted([child1Distance.src, child2Distance.src]))
                    if key in betweens:
                        for ourBetween in betweens[key]:
                            try:
                                print(f"WE FOUND {ourBetween.name}")
                                indent()
                                seenNext = seen.copy()
                                seenNext.add(self.name)
                                seenNext.add(child1Distance.name)
                                seenNext.add(child2Distance.name)
                                rootPos = get_info_pos(ourBetween.name, seen)
                                (x, y) = rootPos
                                offset = child1Distance.offset
                                (xOff, yOff) = offset
                                return x + xOff, y + yOff
                            except NotMeException:
                                print(f"Not {ourBetween.name} :(")
                            finally:
                                unindent()




            raise NotMeException(f"All emergency backups for {self.name} failed")



    def __repr__(self):
        return f"{self.__class__.__name__}('{self.name}', {self.src1} and {self.src2})"

class StuckBetween(Info):
    def __init__(self, name: str, srcMiddle: str, srcEdge: str):
        super().__init__(name)
        self.srcMiddle = srcMiddle
        self.srcEdge = srcEdge

    def get_pos(self, seen: set[str]):
        (middleX, middleY) = get_info_pos(self.srcMiddle, seen)
        (edgeX, edgeY) = get_info_pos(self.srcEdge, seen)

        x = middleX + (edgeX - middleX)
        y = middleY + (edgeY - middleY)
        return (x, y)


    def __repr__(self):
        return f"{self.__class__.__name__}('{self.name}', {self.srcMiddle} to {self.srcEdge})"


class NotMeException(Exception):
    def __init__(self, name):
        super().__init__(f"{name} recursed")

infos: dict[str, list[Info]] = dict()
def get_info_pos(name: str, seen: set[str]):
    if name in seen:
        raise NotMeException(name)
    pos = None
    try:
        print(f"\\{name}->{infos[name]}")
        indent()

        seen = seen.copy()
        seen.add(name)

        for alt in infos[name]:
            try:
                pos = alt.pos(seen)
                print(f"Gained {pos} from {alt}")
                return pos
            except NotMeException:
                print(f"Skipped {alt} as it recursed")

        raise NotMeException(f"{name} failed all connections")
    finally:
        unindent()
        print(f"/{name}<-{pos}")

def parse_info(string: str):
    loc = location.match(string)
    if (loc is not None):
        return Location(loc[1], int(loc[2]), int(loc[3]))
    dist = distance.match(string)
    if (dist is not None):
        return Distance(dist[1], int(dist[2]), int(dist[3]), dist[4])
    bet = between.match(string)
    if (bet is not None):
        return Between(bet[1], bet[2], bet[3])
    raise Exception(f"'{string}' not valid info")

file = open('input.txt', 'r')
inp = [parse_info(line) for line in file]
file.close()
for info in inp:
    connections = info.inverse_connections()

    for connection in [info] + connections:
        if (connection.name not in infos):
            infos[connection.name] = [connection]
        else:
            infos[connection.name].append(connection)

betweens: dict[(str, str),list[Info]] = dict()
for connections in infos:
    for connection in infos[connections]:
        if isinstance(connection, Between):
            key = tuple(sorted([connection.src1, connection.src2]))
            if key in betweens:
                betweens[key].append(connection)
            else:
                betweens[key] = [connection]
checks = ["SHOVEL", "X"]
for check in checks:
    print(f"{check}: {get_info_pos(check, set())}")
    print('\n\n\n\n')
# php: Info = infos["PHP"]
# print(f"PHP: {php.get_pos()}")
