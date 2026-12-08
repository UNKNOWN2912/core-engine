#include "MeshManager.hpp"

std::string MeshManager::CreateMesh(const std::vector<Vertex> &vertices, const std::vector<uint32_t> &indices, std::string_view identifier)
{
    Mesh mesh(vertices, indices);
    return MoveMesh(mesh, identifier);
}

std::string MeshManager::MoveMesh(Mesh &mesh, std::string_view identifier)
{
    mMeshMap[identifier.data()] = std::move(mesh);
    mMeshMap[identifier.data()].SetName(identifier.data());
    return identifier.data();
}
void MeshManager::Clear()
{
    mMeshMap.clear();
}
const std::unordered_map<std::string, Mesh> &MeshManager::GetMap() const
{
    return mMeshMap;
}

void MeshManager::DestroyMesh(std::string_view identifier)
{
}

const Mesh &MeshManager::GetMesh(std::string_view identifier) const
{
    assert(HasMesh(identifier));
    return mMeshMap.at(identifier.data());
}

Mesh &MeshManager::GetMesh(std::string_view identifier)
{
    assert(HasMesh(identifier));
    return mMeshMap.at(identifier.data());
}

bool MeshManager::HasMesh(std::string_view identifier) const
{
    return mMeshMap.contains(identifier.data());
}

// uint64_t MeshManager::mLastMeshId = 0;
// std::unordered_map<std::string, Mesh> MeshManager::mMeshMap;
