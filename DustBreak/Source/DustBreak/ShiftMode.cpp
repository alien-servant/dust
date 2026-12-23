#include "ShiftMode.h"
#include "Camera/CameraComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/DirectionalLightComponent.h"
#include "Engine/StaticMesh.h"
#include "Engine/Canvas.h"
#include "Engine/World.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "glTFRuntimeAsset.h"
#include "glTFRuntimeFunctionLibrary.h"
#include "Modules/ModuleManager.h"

IMPLEMENT_PRIMARY_GAME_MODULE(FDefaultGameModuleImpl,DustBreak,"DustBreak");
AShiftMode::AShiftMode(){DefaultPawnClass=AShiftPlayer::StaticClass();HUDClass=AShiftHUD::StaticClass();}
AShiftPlayer::AShiftPlayer(){
 PrimaryActorTick.bCanEverTick=true;
 SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Stage")));
 Lens=CreateDefaultSubobject<UCameraComponent>(TEXT("Lens"));Lens->SetupAttachment(RootComponent);
 Lens->FieldOfView=78;
}
void AShiftPlayer::BeginPlay(){
 Super::BeginPlay();
 SetActorTransform(FTransform::Identity);
 FglTFRuntimeConfig Config;Config.TransformBaseType=EglTFRuntimeTransformBaseType::YForward;
 Asset=UglTFRuntimeFunctionLibrary::glTFLoadAssetFromFilename(TEXT("Loft/Shift.glb"),true,Config);
 if(!Asset)return;
 for(const auto& Node:Asset->GetNodes()){
  if(Node.MeshIndex<0)continue;
  auto* Mesh=Asset->LoadStaticMesh(Node.MeshIndex,FglTFRuntimeStaticMeshConfig());
  if(!Mesh)return;
  Meshes.Add(Node.Name,Mesh);
 }
 for(const TCHAR* Required:{TEXT("Loft"),TEXT("Coat"),TEXT("Mist"),TEXT("Glove"),TEXT("Thigh"),TEXT("Boot"),TEXT("Cuff"),TEXT("Sleeve"),TEXT("Broom"),TEXT("Mop"),TEXT("Sponge"),TEXT("Roll"),TEXT("Flame"),TEXT("Coal"),TEXT("Lighter"),TEXT("Mess0"),TEXT("Mess1"),TEXT("Mess2")})
  if(!Meshes.Contains(Required))return;
 auto AddLight=[this](FVector P,FColor C,float Power,float Radius){
  auto* L=NewObject<UPointLightComponent>(this);L->SetupAttachment(RootComponent);
  L->SetMobility(EComponentMobility::Movable);L->SetCastShadows(false);L->SetRelativeLocation(P);
  L->SetIntensity(Power);L->SetLightColor(C);L->SetAttenuationRadius(Radius);L->RegisterComponent();return L;
 };
 AddLight({-320,330,281},FColor(255,226,189),4700,940);
 AddLight({490,258,235},FColor(255,220,180),3100,670);
 AddLight({560,-325,255},FColor(255,202,167),2600,660);
 AddLight({-252,-290,286},FColor(208,225,255),3500,796);
 Spark=AddLight(FVector::ZeroVector,FColor(255,150,59),0,78);
 auto* Sun=NewObject<UDirectionalLightComponent>(this);Sun->SetupAttachment(RootComponent);
 Sun->SetMobility(EComponentMobility::Movable);Sun->SetRelativeRotation(FRotator(-14,-111,0));
 Sun->SetIntensity(3.3f);Sun->SetLightColor(FColor(255,222,185));Sun->RegisterComponent();
 auto* Design=Cast<ALoftDesign>(UGameplayStatics::GetActorOfClass(this,ALoftDesign::StaticClass()));
 for(auto& Pair:Meshes){
  if(Pair.Key!=TEXT("Loft")&&!Pair.Key.StartsWith(TEXT("Room_")))continue;
  Pose(Pair.Key,FVector::ZeroVector);
  auto* Piece=Parts.FindChecked(Pair.Key).Get();
  if(Design&&Design->Offsets.Contains(Pair.Key))Piece->SetWorldTransform(Design->Offsets.FindChecked(Pair.Key));
  if(Pair.Key==TEXT("Room_Horizon"))Piece->SetCastShadow(false);
 }
 Ready=true;
}
void AShiftPlayer::Pose(FString Name,FVector At,FRotator Rot,FVector Scale){
 auto& C=Parts.FindOrAdd(Name);
 if(!C){
  FString Key,Id;if(!Name.Split(TEXT(":"),&Key,&Id))Key=Name;
  C=NewObject<UStaticMeshComponent>(this);C->SetupAttachment(RootComponent);
  C->SetMobility(EComponentMobility::Movable);C->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  C->SetStaticMesh(Meshes.FindChecked(Key).Get());if(Key==TEXT("Mist"))C->SetCastShadow(false);C->RegisterComponent();
 }
 C->SetWorldTransform(FTransform(Rot,At,Scale));C->SetVisibility(true);
}
void AShiftPlayer::InputFrame(){
 auto* PC=Cast<APlayerController>(GetController());if(!PC)return;
 int32 W,H;PC->GetViewportSize(W,H);if(!W||!H)return;
 Stick=FVector2D::ZeroVector;
 if(PC->IsInputKeyDown(EKeys::W))Stick.Y++;
 if(PC->IsInputKeyDown(EKeys::S))Stick.Y--;
 if(PC->IsInputKeyDown(EKeys::D))Stick.X++;
 if(PC->IsInputKeyDown(EKeys::A))Stick.X--;
 if(PC->WasInputKeyJustPressed(EKeys::M))Map=!Map;
 bool Act=PC->WasInputKeyJustPressed(EKeys::SpaceBar);
 for(int i=0;i<10;i++){
  float X=0,Y=0;bool Down=false;
  PC->GetInputTouchState(static_cast<ETouchIndex::Type>(i),X,Y,Down);X/=W;Y/=H;
  if(!Down){Pressed[i]=false;if(Drag==i)Drag=-1;continue;}
  if(!Pressed[i]){
   if(X>.78&&Y>.62)Act=true;
   else if(X>.79&&Y<.23)Map=!Map;
   else if(Y>.78&&X>=.32&&X<.68&&Game.active==-1)Game.tool=FMath::Clamp(int((X-.32)/.12),0,2);
   else if(X>.3&&Drag<0){Drag=i;LastX=X;}
  }
  if(Drag==i){Yaw+=(LastX-X)*190;LastX=X;}
  else if(X<.30&&Y>.45)Stick=FVector2D((X-.15)*W/(H*.13),(.765-Y)/.13);
  Pressed[i]=true;
 }
 if(Stick.Size()>1)Stick.Normalize();
 if(Act){
  if(Game.won()){UGameplayStatics::OpenLevel(this,FName(TEXT("/Engine/Maps/Entry")));return;}
  Game.use();
 }
}
static float Fade(float T,float A,float B){return FMath::SmoothStep(A,B,T);}
void AShiftPlayer::ActorPose(int Index,FVector Pos,float Facing,float Phase,float Move){
 const bool Break=Index==0&&Game.active==-2,Clean=Index==0&&Game.active>=0;
 const float T=Game.elapsed,Grip=Break?Fade(T,0,.76)*(1-Fade(T,2.22,3.13)):0;
 const float Strike=Break?Fade(T,.24,.95)*(1-Fade(T,1.71,2.4)):0;
 const float Bend=Clean?Fade(T,0,.26)*(1-Fade(T,.85,1.15)):0;
 const float Drop=Bend*(Game.tool==2?31:8)+FMath::Abs(FMath::Sin(Phase))*Move*3;
 FRotator R(0,Facing-90,0);
 auto P=[&](FVector V){return Pos+R.RotateVector(V);};
 auto Limb=[&](FString Key,FVector A,FVector B,float Len){
  FVector D=R.RotateVector(B-A);
  Pose(Key,P(A),FQuat::FindBetweenNormals(FVector::DownVector,D.GetSafeNormal()).Rotator(),{1,1,D.Size()/Len});
 };
 FString Id=FString::Printf(TEXT(":%d"),Index);
 FRotator Torso=R;Torso.Roll=Bend*(Game.tool==2?33:10);
 FVector Pivot(0,0,88);
 FVector Offset=P(Pivot)-Torso.RotateVector(Pivot)-FVector(0,0,Drop-.38*FMath::Sin(Clock*2.7));
 Pose(TEXT("Coat")+Id,Offset,Torso);
 if(Break)for(int i=0;i<16;i++){
  float Age=T-2.05f-.035f*i;
  if(Age<0||Age>1.04f)continue;
  double Size=(3+Age*31)*Fade(Age,0,.1)*(1-Fade(Age,.76,1.04));
  Pose(FString::Printf(TEXT("Mist:%d"),i),P(FVector(7*Age*FMath::Sin(i*.73+Age*4),19+Age*46,155+Age*Age*35+2*FMath::Cos(i+Age*6))),R,{Size,Size,Size});
 }
 for(int K:{-1,1}){
  FString Tag=Id+FString::FromInt(K+1);
  float Swing=K*FMath::Sin(Phase)*Move;
  FVector Hip(9.6*K,0,88-Drop),Foot(10*K,26*Swing-10*Bend,0);
  float Lift=FMath::Max(0.f,K*FMath::Cos(Phase))*Move*10;
  Foot.Z=Lift;
  FVector Knee=(Hip+Foot)*.5+FVector(0,4+Drop*.79+Lift,4);
  Limb(TEXT("Thigh")+Tag,Hip,Knee,40);
  Limb(TEXT("Boot")+Tag,Knee,Foot,48.3);
  FVector Shoulder=R.UnrotateVector(Offset+Torso.RotateVector({21.*K,0,134})-Pos);
  FVector Hand(30*K,9-24*Swing,76-Drop);
  if(Index==0){
   if(K==1){
    Hand={30,28-6*Swing,91-Drop};
    if(Clean){
     auto J=Game.jobs[Game.active];
     float Reach=FMath::Min(112.f,std::hypot(J.x-Game.x,J.y-Game.y));
     Hand=FMath::Lerp(Hand,FVector(8+10*FMath::Sin(T*13),Reach*.48,Game.tool==2?13:67),double(Bend));
    }
    Hand=FMath::Lerp(Hand,FVector(3.5,23.5,154),double(Grip));
    if(Break){
     Pose(TEXT("Roll"),P(Hand+FVector(-3.5,0,1)),R);
     if(T>1.18)Pose(TEXT("Coal"),P(Hand+FVector(-3.5,5,1)),R);
    }else{
     FVector Tip(30,49,1);
     if(Clean){auto J=Game.jobs[Game.active];Tip=FMath::Lerp(Tip,FVector(9*FMath::Sin(T*13),std::hypot(J.x-Game.x,J.y-Game.y)+8*FMath::Cos(T*13),3),double(Bend));}
     if(Game.tool==2)Pose(TEXT("Sponge"),P(Clean?Tip:Hand),R);
     else {FVector D=R.RotateVector(Hand-Tip);Pose(Game.tool==0?TEXT("Broom"):TEXT("Mop"),P(Tip),FQuat::FindBetweenNormals(FVector::UpVector,D.GetSafeNormal()).Rotator(),{1,1,D.Size()/85});}
    }
   }else{
    Hand=FMath::Lerp(Hand,FVector(-3,28.5,144),double(Strike));
    if(Break&&T>.12&&T<2.48){
     Pose(TEXT("Lighter"),P(Hand+FVector(2,0,0)),R);
     if(T>1.04&&T<1.67){
      FVector Fire=P(Hand+FVector(2,0,7));float Flicker=1+.12*FMath::Sin(T*51);
      Pose(TEXT("Flame"),Fire,R,{1,1,Flicker});Spark->SetWorldLocation(Fire);Spark->SetIntensity(19*Flicker);
     }
    }
   }
  }
  FVector Axis=Hand-Shoulder;
  FVector Out=FVector::VectorPlaneProject(FVector(.47*K,-.75,-1),Axis.GetSafeNormal()).GetSafeNormal();
  FVector Elbow=Shoulder+Axis*.53+Out*FMath::Sqrt(FMath::Max(0.,900-Axis.SizeSquared()*.25));
  Limb(TEXT("Sleeve")+Tag,Shoulder,Elbow,31.4);Limb(TEXT("Cuff")+Tag,Elbow,Hand,27);
  Pose(TEXT("Glove")+Tag,P(Hand),R,{double(-K),1,1});
 }
}
void AShiftPlayer::Tick(float DeltaSeconds){
 Super::Tick(DeltaSeconds);if(!Ready)return;
 float Dt=FMath::Min(.065f,DeltaSeconds);Clock+=Dt;InputFrame();Game.tick(Dt);
 FRotator View(0,Yaw,0);
 FVector Motion=View.RotateVector({Stick.Y,Stick.X,0});
 float Move=Game.active==-1&&!Game.won()?Stick.Size():0;
 if(Move>.08){
  Game.walk(Motion.X*Dt*262,Motion.Y*Dt*262);
  Face=FMath::FixedTurn(Face,float(Motion.Rotation().Yaw),480*Dt);Stride+=Dt*Move*9.4;
 }
 if(Game.active>=0){
  auto J=Game.jobs[Game.active];
  Face=FMath::FixedTurn(Face,float(FVector(J.x-Game.x,J.y-Game.y,0).Rotation().Yaw),630*Dt);
 }
 static const FVector Route[]={{320,162,0},{65,162,0},{35,-30,0},{-370,-65,0},{-310,-455,0},{50,-240,0},{60,165,0},{320,165,0},{320,-370,0}};
 bool Roam=Loops<2&&!Game.won();
 if(Roam){
  FVector D=Route[Way]-Pal;PalYaw=FMath::FixedTurn(PalYaw,float(D.Rotation().Yaw),Dt*360);
  Pal+=D.GetClampedToMaxSize(151*Dt);PalStride+=Dt*6;
  if(D.Size()<8){
   if((Way==2||Way==3||Way==5)&&Game.count<18){
    bool Fresh=true;
    for(int i=0;i<Game.count;i++)if(!Game.jobs[i].done&&std::hypot(Pal.X-Game.jobs[i].x,Pal.Y-Game.jobs[i].y)<80)Fresh=false;
    if(Fresh)Game.jobs[Game.count++]={float(Pal.X),float(Pal.Y),Way==3?0:1};
   }
   if(++Way==9){Way=0;Loops++;}
  }
 }
 for(auto& E:Parts)if(E.Key!=TEXT("Loft")&&!E.Key.StartsWith(TEXT("Room_")))E.Value->SetVisibility(false);

 Spark->SetIntensity(0);
 FVector Pos(Game.x,Game.y,0);
 ActorPose(0,Pos,Face,Stride,Move);ActorPose(1,Pal,PalYaw,PalStride,Roam?.65f:0.f);
 for(int i=0;i<Game.count;i++){
  auto J=Game.jobs[i];if(J.done)continue;
  double S=i==Game.active?1-Game.elapsed/1.16:1;
  Pose(FString::Printf(TEXT("Mess%d:%d"),J.tool,i),{J.x,J.y,2.5},FRotator(0,37*i,0),{S,S,1});
 }
 FVector Aim=Pos+FVector(0,0,96),Eye=Pos+FVector(0,0,221)-View.Vector()*340;
 if(Game.active==-2){
  const FRotator Head(0,Face,0);Aim=Pos+Head.RotateVector({18,0,153});Eye=Pos+Head.RotateVector({61,59,161});
 }
 // Pull the camera inside the room before it crosses a partition.
 for(int i=1;i<=42;i++){
  FVector V=FMath::Lerp(Aim,Eye,i/42.);
  if(FMath::Abs(V.X)>779||FMath::Abs(V.Y)>575||
    (FMath::Abs(V.X-190)<17&&(V.Y>300||V.Y<89))||(V.X>410&&FMath::Abs(V.Y)<18)){
   Eye=FMath::Lerp(Aim,Eye,FMath::Max(.01,(i-1)/42.));break;
  }
 }
 if(FVector::Dist(Eye,Aim)<74&&Game.active!=-2){Eye=Pos+FVector(0,0,305);Aim=Pos+View.Vector()*37;}
 Lens->SetWorldLocationAndRotation(Eye,(Aim-Eye).Rotation());
}
void AShiftHUD::DrawHUD(){
 Super::DrawHUD();auto* P=Cast<AShiftPlayer>(GetOwningPlayerController()->GetPawn());if(!P||!Canvas)return;
 const auto& G=P->Game;float W=Canvas->SizeX,H=Canvas->SizeY,U=H/480.f;
 FLinearColor Dark(.012,.018,.022,.87),Gold(1,.61,.21,1),White(.97,.94,.87,1);
 auto Label=[&](FString S,float X,float Y,float Size,FLinearColor C){
  float A,B;GetTextSize(S,A,B,nullptr,U*Size);DrawText(S,C,X*W-A*.5,Y*H-B*.5,nullptr,U*Size);
 };
 if(!P->Ready){Label(TEXT("Scene unavailable. Check Loft/Shift.glb"),.5,.5,1.5,Gold);return;}
 if(G.won()){
  DrawRect(Dark,0,0,W,H);Label(TEXT("SPOTLESS"),.5,.42,3,Gold);
  Label(FString::Printf(TEXT("%d cleaned    /    %d breaks"),G.score,G.breaks),.5,.53,1.5,White);
  Label(TEXT("Play again"),.885,.79,1.4,Gold);return;
 }
 if(P->Map){
  float S=H*.00051f;
  auto X=[&](float V){return W*.5f+V*S;};auto Y=[&](float V){return H*.478f-V*S;};
  DrawRect(Dark,X(-800),Y(600),1600*S,1200*S);
  for(auto B:Dust::Blocks)DrawRect(FLinearColor(.19,.2,.2),X(B.x-B.w),Y(B.y+B.h),2*B.w*S,2*B.h*S);
  for(int i=0;i<G.count;i++){auto J=G.jobs[i];if(!J.done)DrawRect(Gold,X(J.x)-4*U,Y(J.y)-4*U,8*U,8*U);}
  DrawRect(White,X(G.x)-6*U,Y(G.y)-6*U,12*U,12*U);
 }else{
  for(int i=0;i<G.count;i++){
   auto J=G.jobs[i];if(J.done||std::hypot(J.x-G.x,J.y-G.y)>480)continue;
   FVector2D Screen;
   if(GetOwningPlayerController()->ProjectWorldLocationToScreen({J.x,J.y,32},Screen)){
    DrawRect(Gold,Screen.X-5*U,Screen.Y-U,10*U,2*U);DrawRect(Gold,Screen.X-U,Screen.Y-5*U,2*U,10*U);
   }
  }
 }
 DrawRect(Dark,.034*W,.042*H,.257*W,.103*H);
 Label(FString::Printf(TEXT("DUST BREAK    %d / %d"),G.score,G.count),.16,.086,1.22,White);
 DrawRect(Gold,.049*W,.124*H,.224*W*G.energy/4,3*U);
 DrawRect(Dark,.827*W,.047*H,.14*W,.089*H);Label(P->Map?TEXT("Close"):TEXT("Floor plan"),.897,.09,1.22,White);
 for(int i=0;i<32;i++){
  float A=i*PI/16;DrawRect(White,.15*W+.128*H*FMath::Cos(A),.765*H+.128*H*FMath::Sin(A),2*U,2*U);
 }
 DrawRect(Dark,.15*W+P->Stick.X*.11*H-16*U,.765*H-P->Stick.Y*.11*H-16*U,32*U,32*U);
 const TCHAR* Tools[]={TEXT("Broom"),TEXT("Mop"),TEXT("Sponge")};
 for(int i=0;i<3;i++){
  DrawRect(G.tool==i?Gold:Dark,(.32+i*.12)*W,.817*H,.114*W,.125*H);
  Label(Tools[i],.377+i*.12,.879,1.16,G.tool==i?Dark:White);
 }
 int N=G.nearby();
 FString Prompt=G.active==-2?(G.elapsed<1.65?TEXT("Lighting up"):TEXT("Smoke break")):G.active>=0?TEXT("Cleaning"):!G.energy?TEXT("Take a break"):N<0?TEXT("Find a spill"):G.jobs[N].tool==G.tool?TEXT("Clean"):FString(TEXT("Equip "))+Tools[G.jobs[N].tool];
 DrawRect(Gold,.79*W,.69*H,.187*W,.199*H);Label(Prompt,.883,.79,1.18,Dark);
}

ALoftDesign::ALoftDesign(){
 SetRootComponent(CreateDefaultSubobject<USceneComponent>(TEXT("Floor")));
}
void ALoftDesign::ClearPreview(){
 for(auto& C:PreviewParts)if(IsValid(C))C->DestroyComponent();
 PreviewParts.Reset();SourceScene=nullptr;
}
void ALoftDesign::BeginPlay(){Super::BeginPlay();ClearPreview();}
void ALoftDesign::PreviewLoft(){
 ClearPreview();
 FglTFRuntimeConfig Config;Config.TransformBaseType=EglTFRuntimeTransformBaseType::YForward;
 SourceScene=UglTFRuntimeFunctionLibrary::glTFLoadAssetFromFilename(TEXT("Loft/Shift.glb"),true,Config);
 if(!SourceScene)return;
 Modify();
 for(const auto& Node:SourceScene->GetNodes()){
  if(Node.MeshIndex<0||!(Node.Name==TEXT("Loft")||Node.Name.StartsWith(TEXT("Room_"))))continue;
  auto* Piece=NewObject<UStaticMeshComponent>(this,NAME_None,RF_Transient);
  Piece->SetupAttachment(RootComponent);Piece->SetCollisionEnabled(ECollisionEnabled::NoCollision);
  Piece->SetStaticMesh(SourceScene->LoadStaticMesh(Node.MeshIndex,FglTFRuntimeStaticMeshConfig()));
  Piece->SetCastShadow(Node.Name!=TEXT("Room_Horizon"));
  if(!Offsets.Contains(Node.Name))Offsets.Add(Node.Name,FTransform::Identity);
  Piece->SetRelativeTransform(Offsets.FindChecked(Node.Name));
  Piece->SetHiddenInGame(true);Piece->RegisterComponent();PreviewParts.Add(Piece);
 }
}
