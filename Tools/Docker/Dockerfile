# Official Epic Games Unreal Engine 5.4 Linux container
# Requires Epic-linked GitHub account & `docker login ghcr.io`
FROM ghcr.io/epicgames/unreal-engine:dev-slim-5.4

USER ue4
WORKDIR /project

# Default command builds the Editor target for Linux Development
ENTRYPOINT ["/home/ue4/UnrealEngine/Engine/Build/BatchFiles/Linux/Build.sh"]
CMD ["OperationEuropeanFrontEditor", "Linux", "Development", "-Project=/project/OperationEuropeanFront.uproject", "-WaitMutex"]
