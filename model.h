#ifndef MODEL_H
#define MODEL_H

#include <assimp/Importer.hpp>
#include <assimp/scene.h>
#include <assimp/postprocess.h>

#include <memory>
#include <string>
#include <vector>
#include <iostream>
#include "mesh.h"

inline void collectPositions(const aiScene* scene, const aiNode* node, const aiMatrix4x4& parent, std::vector<float>& out) {
	aiMatrix4x4 transform = parent * node->mTransformation;
	for (unsigned int i = 0; i < node->mNumMeshes; ++i) {
		const aiMesh* m = scene->mMeshes[node->mMeshes[i]];
		for (unsigned int f = 0; f < m->mNumFaces; ++f) {
			const aiFace& face = m->mFaces[f];
			if (face.mNumIndices != 3) continue;
			for (unsigned int k = 0; k < 3; ++k) {
				aiVector3D v = transform * m->mVertices[face.mIndices[k]];
				out.push_back(v.x);
				out.push_back(v.y);
				out.push_back(v.z);
			}
		}
	}
	for (unsigned int c = 0; c < node->mNumChildren; ++c)
		collectPositions(scene, node->mChildren[c], transform, out);
}

inline std::shared_ptr<Mesh> loadModel(const std::string& path) {
	Assimp::Importer importer;
	const aiScene* scene = importer.ReadFile(path, aiProcess_Triangulate | aiProcess_JoinIdenticalVertices);

	if (!scene || (scene->mFlags & AI_SCENE_FLAGS_INCOMPLETE) || !scene->mRootNode) {
		std::cout << "ASSIMP::ERROR:: " << importer.GetErrorString() << std::endl;
		return nullptr;
	}

	std::vector<float> positions;
	collectPositions(scene, scene->mRootNode, aiMatrix4x4(), positions);

	if (positions.empty()) {
		std::cout << "MODEL HAS NO TRIANGLES: " << path << std::endl;
		return nullptr;
	}
	return std::make_shared<Mesh>(positions);
}
#endif // !MODEL_H
