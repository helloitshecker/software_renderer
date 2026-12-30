import argparse
from pathlib import Path
import struct
import time

import numpy as np

def intsub1(s):
    if s == '':
        return None
    elif s[0] == '-':
        return int(s)
    else:
        return int(s)-1

def list3(l):
    l = list(l)
    if len(l) == 1:
        return [l[0], None, None]
    if len(l) == 2:
        return [l[0], l[1], None]
    return l

def debug(s):
    if args.verbose:
        print(f"VERBOSE: {s}")

def parse_obj(path):
    timestart = time.time()

    if not path.is_file():
        parser.error(f"Invaid Path: {path}")

    filedata = ""

    with open(path, 'r') as file:
        filedata = file.read()

        if filedata == "":
            parser.error(f"{path} is empty file!")

    filedata = filedata.split('\n')
   
    vertices        = []
    uvs             = []
    normals         = []
    vertexindices   = []
    uvindices       = []
    normalindices   = []

    for line in filedata:
        linetokens = line.split(' ')

        match linetokens[0]:
            case "#":
                continue
            case "mtllib":
                debug(f"MTL File: {linetokens[1]}")
            case "o":
                debug(f"Object Name: {linetokens[1]}")
            case "v":
                vertices.append(list(map(float, linetokens[1:])))
            case "vt":
                uvs.append(list(map(float, linetokens[1:])))
            case "vn":
                normals.append(list(map(float, linetokens[1:])))
            case "f":
                f0 = list3(map(intsub1, linetokens[1].split('/')))
                f1 = list3(map(intsub1, linetokens[2].split('/')))
                f2 = list3(map(intsub1, linetokens[3].split('/')))

                if f0[0] != None:
                    if f0[0] < 0: #pyright: ignore
                        f0[0] += len(vertices) #pyright: ignore
                    if f1[0] < 0: #pyright: ignore
                        f1[0] += len(vertices) #pyright: ignore 
                    if f2[0] < 0: #pyright: ignore
                        f2[0] += len(vertices) #pyright: ignore
                
                if f0[1] != None:
                    if f0[1] < 0: #pyright: ignore
                        f0[1] += len(uvs) #pyright: ignore
                    if f1[1] < 0: #pyright: ignore
                        f1[1] += len(uvs) #pyright: ignore 
                    if f2[1] < 0: #pyright: ignore
                        f2[1] += len(uvs) #pyright: ignore
                
                if f0[2] != None:
                    if f0[2] < 0: #pyright: ignore
                        f0[2] += len(normals) #pyright: ignore
                    if f1[2] < 0: #pyright: ignore
                        f1[2] += len(normals) #pyright: ignore 
                    if f2[2] < 0: #pyright: ignore
                        f2[2] += len(normals) #pyright: ignore
                
                if f0[0] == None:
                    f0[0] = -1
                    f1[0] = -1
                    f2[0] = -1
                
                if f0[1] == None:
                    f0[1] = -1
                    f1[1] = -1
                    f2[1] = -1
                
                if f0[2] == None:
                    f0[2] = -1
                    f1[2] = -1
                    f2[2] = -1

                vertexindices.append(f0[0])
                vertexindices.append(f1[0])
                vertexindices.append(f2[0])
                uvindices.append(f0[1])
                uvindices.append(f1[1])
                uvindices.append(f2[1])
                normalindices.append(f0[2])
                normalindices.append(f1[2])
                normalindices.append(f2[2])
                
            case _:
                debug(f"Discarded: {line}")

    timeend = time.time()
    unique = set(zip(vertexindices, uvindices, normalindices))
    
    debug(f"Vertex Count: {len(vertices)}")
    debug(f"UV Count:     {len(uvs)}")
    debug(f"Normal Count: {len(normals)}")
    debug(f"Vertex Index Count: {len(vertexindices)}")
    debug(f"UV Index Count:     {len(uvindices)}")
    debug(f"Normal Index Count: {len(normalindices)}")
    debug(f"Time Taken to parse: {int((timeend-timestart)*1000)}ms")
    debug(f"Unique vertices: {len(unique)}")

    return [
        vertices,
        uvs,
        normals,
        vertexindices,
        uvindices,
        normalindices
    ]

def baketofile(filename, vertices, uvs, normals, indices):
    with open(filename, "wb") as file:
        header = struct.pack(
            "<4q",
            4122545413955139894,
            1,
            len(vertices),
            len(indices),
        )

        file.write(header)

        np.asarray(vertices, dtype="<f4").tofile(file)
        np.asarray(uvs, dtype="<f4").tofile(file)
        np.asarray(normals, dtype="<f4").tofile(file)
        np.asarray(indices, dtype="<i4").tofile(file)

def unify_indices(vertices, uvs, normals, vertexindices, uvindices, normalindices):
    lookup = {}

    newvertices = []
    newuvs = []
    newnormals = []
    indices = []

    for v, vt, vn in zip(vertexindices, uvindices, normalindices, strict=True):
        key = (v, vt, vn)

        if key not in lookup:
            lookup[key] = len(newvertices)

            newvertices.append(vertices[v])
            newuvs.append(uvs[vt] if vt != -1 else [0.0, 0.0])
            newnormals.append(normals[vn] if vn != -1 else [0.0, 0.0, 0.0])

        indices.append(lookup[key])

    return [newvertices, newuvs, newnormals, indices]


if __name__ == '__main__':

    parser = argparse.ArgumentParser(description="Mesh Compiler")

    parser.add_argument("input", type=Path, help="Input OBJ File")
    parser.add_argument("-o", "--output", type=Path, required=True, help="Output Mesh File")
    parser.add_argument("-c", "--compress", action="store_true", help="Enable Compression")
    parser.add_argument("-v", "--verbose", action="store_true", help="Turn on verbose output")

    args = parser.parse_args()
    
    print(f"Parsing {args.input}...")
    parsed = parse_obj(args.input)
    print("Unifying Indices...")
    unified = unify_indices(*parsed)
    print("Parsing Complete")
    print(f"Writing to {args.output}...")
    baketofile(args.output, *unified) 
    print("Write complete :)")
