#pragma once
#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "GameFramework/Pawn.h"
#include "Shift.h"
#include "ShiftMode.generated.h"

UCLASS()
class AShiftMode : public AGameModeBase {
 GENERATED_BODY()
public:
 AShiftMode();
};
UCLASS()
class AShiftPlayer : public APawn {
 GENERATED_BODY()
public:
 AShiftPlayer();
 virtual void BeginPlay() override;
 virtual void Tick(float DeltaSeconds) override;
 Dust::Round Game;
 bool Ready=false,Map=false;
 FVector2D Stick=FVector2D::ZeroVector;
 float Yaw=90;
private:
 UPROPERTY() TObjectPtr<class UCameraComponent> Lens;
 UPROPERTY() TObjectPtr<class UglTFRuntimeAsset> Asset;
 UPROPERTY() TMap<FString,TObjectPtr<class UStaticMesh>> Meshes;
 UPROPERTY() TMap<FString,TObjectPtr<class UStaticMeshComponent>> Parts;
 UPROPERTY() TObjectPtr<class UPointLightComponent> Spark;
 void Pose(FString Name,FVector At,FRotator Rot=FRotator::ZeroRotator,FVector Scale=FVector::OneVector);
 void InputFrame();
 void ActorPose(int Index,FVector Pos,float Facing,float Phase,float Move);
 float Face=90,Stride=0,Clock=0,PalStride=0,PalYaw=90;
 FVector Pal=FVector(320,-370,0);
 int Way=0,Loops=0,Drag=-1;
 bool Pressed[10]={};
 float LastX=0;
};
UCLASS()
class AShiftHUD : public AHUD {
 GENERATED_BODY()
public:
 virtual void DrawHUD() override;
};

// Place at the origin in an empty level for art direction in the Unreal viewport.
UCLASS()
class ALoftDesign : public AActor {
 GENERATED_BODY()
public:
 ALoftDesign();
 UPROPERTY(EditAnywhere,Category="Dust Break")
 TMap<FString,FTransform> Offsets;
 UFUNCTION(CallInEditor,Category="Dust Break")
 void PreviewLoft();
 UFUNCTION(CallInEditor,Category="Dust Break")
 void ClearPreview();
 virtual void BeginPlay() override;
private:
 UPROPERTY(Transient) TObjectPtr<class UglTFRuntimeAsset> SourceScene;
 UPROPERTY(Transient) TArray<TObjectPtr<class UStaticMeshComponent>> PreviewParts;
};
