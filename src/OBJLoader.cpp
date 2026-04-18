#include "OBJLoader.h"
#include <fstream>
#include <sstream>
#include <iostream>

// Accumulate tangents per vertex
static void accumulateTangent(
    unsigned int i0, unsigned int i1, unsigned int i2,
    const std::vector<float>& vertices,
    const std::vector<float>& texCoords,
    std::vector<glm::vec3>& tangentSums,
    std::vector<int>& tangentCounts
) {
    glm::vec3 p0(vertices[i0*3], vertices[i0*3+1], vertices[i0*3+2]);
    glm::vec3 p1(vertices[i1*3], vertices[i1*3+1], vertices[i1*3+2]);
    glm::vec3 p2(vertices[i2*3], vertices[i2*3+1], vertices[i2*3+2]);

    glm::vec2 uv0(texCoords[i0*2], texCoords[i0*2+1]);
    glm::vec2 uv1(texCoords[i1*2], texCoords[i1*2+1]);
    glm::vec2 uv2(texCoords[i2*2], texCoords[i2*2+1]);

    glm::vec3 deltaPos1 = p1 - p0;
    glm::vec3 deltaPos2 = p2 - p0;
    glm::vec2 deltaUV1 = uv1 - uv0;
    glm::vec2 deltaUV2 = uv2 - uv0;

    float r = 1.0f / (deltaUV1.x * deltaUV2.y - deltaUV1.y * deltaUV2.x);
    glm::vec3 tangent = (deltaPos1 * deltaUV2.y - deltaPos2 * deltaUV1.y) * r;

    tangentSums[i0] += tangent; tangentCounts[i0]++;
    tangentSums[i1] += tangent; tangentCounts[i1]++;
    tangentSums[i2] += tangent; tangentCounts[i2]++;
}

RawModel OBJLoader::loadObjModel(const std::string& fileName, Loader& loader) {
    std::ifstream file("res/" + fileName + ".obj");

    if (!file.is_open()) {
        std::cerr << "Failed to open file: res/" << fileName << ".obj\n";
        exit(EXIT_FAILURE);
    }

    std::vector<glm::vec3> positions;
    std::vector<glm::vec2> texCoords0;
    std::vector<glm::vec3> normals0;

    std::vector<float> vertices;
    std::vector<float> texCoords;
    std::vector<float> normals;
    std::vector<unsigned int> indices;

    std::unordered_map<Vertex, unsigned int, VertexHasher> uniqueVertexMap;
    unsigned int nextIndex = 0;

    // tangent accumulators
    std::vector<glm::vec3> tangentSums;
    std::vector<int> tangentCounts;

    std::string line;
    while (std::getline(file, line)) {
        std::istringstream ss(line);
        std::string prefix;
        ss >> prefix;

        if (prefix == "v") {
            float x, y, z;
            ss >> x >> y >> z;
            positions.push_back(glm::vec3(x, y, z));
        } else if (prefix == "vt") {
            float u, v;
            ss >> u >> v;
            texCoords0.push_back(glm::vec2(u, v));
        } else if (prefix == "vn") {
            float nx, ny, nz;
            ss >> nx >> ny >> nz;
            normals0.push_back(glm::vec3(nx, ny, nz));
        } else if (prefix == "f") {
            std::string token;
            std::vector<std::string> faceVertices;

            while (ss >> token) {
                faceVertices.push_back(token);
            }

            // triangulate (fan method)
            for (size_t i = 1; i < faceVertices.size() - 1; ++i) {
                unsigned int i0 = processVertex(faceVertices[0], positions, texCoords0, normals0,
                                                uniqueVertexMap, nextIndex,
                                                vertices, texCoords, normals, indices);
                unsigned int i1 = processVertex(faceVertices[i], positions, texCoords0, normals0,
                                                uniqueVertexMap, nextIndex,
                                                vertices, texCoords, normals, indices);
                unsigned int i2 = processVertex(faceVertices[i+1], positions, texCoords0, normals0,
                                                uniqueVertexMap, nextIndex,
                                                vertices, texCoords, normals, indices);

                if (tangentSums.size() < nextIndex) {
                    tangentSums.resize(nextIndex, glm::vec3(0.0f));
                    tangentCounts.resize(nextIndex, 0);
                }

                accumulateTangent(i0, i1, i2, vertices, texCoords, tangentSums, tangentCounts);
            }
        }
    }

    file.close();

    // flatten tangents
    std::vector<float> tangents;
    tangents.reserve(vertices.size());
    for (size_t i = 0; i < tangentSums.size(); i++) {
        glm::vec3 avg = tangentCounts[i] > 0 ?
                        glm::normalize(tangentSums[i] / (float)tangentCounts[i]) :
                        glm::vec3(0.0f, 0.0f, 0.0f);

        tangents.push_back(avg.x);
        tangents.push_back(avg.y);
        tangents.push_back(avg.z);
    }

    return loader.loadToVAO(
        vertices.data(), vertices.size() * sizeof(float),
        texCoords.data(), texCoords.size() * sizeof(float),
        normals.data(), normals.size() * sizeof(float),
        tangents.data(), tangents.size() * sizeof(float),
        indices.data(), indices.size() * sizeof(unsigned int)
    );
}

unsigned int OBJLoader::processVertex(
    const std::string& token,
    const std::vector<glm::vec3>& positions,
    const std::vector<glm::vec2>& texCoords0,
    const std::vector<glm::vec3>& normals0,
    std::unordered_map<Vertex, unsigned int, VertexHasher>& uniqueVertexMap,
    unsigned int& nextIndex,
    std::vector<float>& vertices,
    std::vector<float>& texCoords,
    std::vector<float>& normals,
    std::vector<unsigned int>& indices
) {
    std::istringstream ss(token);
    std::string vStr, vtStr, vnStr;

    std::getline(ss, vStr, '/');
    std::getline(ss, vtStr, '/');
    std::getline(ss, vnStr, '/');

    int v = std::stoi(vStr) - 1;
    int vt = !vtStr.empty() ? std::stoi(vtStr) - 1 : 0;
    int vn = !vnStr.empty() ? std::stoi(vnStr) - 1 : 0;

    Vertex vertex = { v, vt, vn };

    auto it = uniqueVertexMap.find(vertex);
    if (it != uniqueVertexMap.end()) {
        indices.push_back(it->second);
        return it->second;
    }

    glm::vec3 pos = positions[v];
    vertices.push_back(pos.x);
    vertices.push_back(pos.y);
    vertices.push_back(pos.z);

    glm::vec2 tex = texCoords0[vt];
    texCoords.push_back(tex.x);
    texCoords.push_back(tex.y);

    glm::vec3 norm = normals0[vn];
    normals.push_back(norm.x);
    normals.push_back(norm.y);
    normals.push_back(norm.z);

    uniqueVertexMap[vertex] = nextIndex;
    indices.push_back(nextIndex);
    return nextIndex++;
}